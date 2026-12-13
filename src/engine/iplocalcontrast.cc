/* -*- C++ -*-
 *
 *  This file is part of ART.
 *
 *  Copyright (c) 2004-2019 the RawTherapee developers
 *  Copyright (c) 2017-2026 Alberto Griggio <alberto.griggio@gmail.com>
 *
 *  Ported from G'MIC by Alberto Griggio <alberto.griggio@gmail.com>
 *
 *  The original implementation in G'MIC was authored by Arto Huotari, and was
 *  released under the CeCILL free software license (see
 *  http://www.cecill.info/licences/Licence_CeCILL_V2-en.html)
 *
 *  ART is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  ART is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with ART.  If not, see <http://www.gnu.org/licenses/>.
 */

#ifdef _OPENMP
#include <omp.h>
#endif

#include "array2D.h"
#include "wavelet.h"
#include "curves.h"
#include "gauss.h"
#include "improcfun.h"
#include "masks.h"
#include "gpu/stage.h"

namespace art { namespace engine {

namespace {

class WavOpacityCurveWL {
private:
    LUTf lutOpacityCurveWL; // 0xffff range
    void Set(const Curve &pCurve);

public:
    virtual ~WavOpacityCurveWL() {};
    WavOpacityCurveWL();

    void Reset();
    void Set(const Curve *pCurve);
    void Set(const std::vector<double> &curvePoints);
    float operator[](float index) const
    {
        return lutOpacityCurveWL ? lutOpacityCurveWL[index] : 0.f;
    }

    operator bool(void) const { return lutOpacityCurveWL; }
};

WavOpacityCurveWL::WavOpacityCurveWL() {}

void WavOpacityCurveWL::Reset() { lutOpacityCurveWL.reset(); }

void WavOpacityCurveWL::Set(const Curve &pCurve)
{
    if (pCurve.isIdentity()) {
        lutOpacityCurveWL.reset(); // raise this value if the quality suffers
                                   // from this number of samples
        return;
    }

    lutOpacityCurveWL(501); // raise this value if the quality suffers from this
                            // number of samples

    for (int i = 0; i < 501; i++) {
        lutOpacityCurveWL[i] = pCurve.getVal(double(i) / 500.);
    }
}

void WavOpacityCurveWL::Set(const std::vector<double> &curvePoints)
{
    if (!curvePoints.empty() && curvePoints[0] > art::utils::FCT_Linear &&
        curvePoints[0] < art::utils::FCT_Unchanged) {
        FlatCurve tcurve(curvePoints, false, CURVES_MIN_POLY_POINTS / 2);
        tcurve.setIdentityValue(0.);
        Set(tcurve);
    } else {
        Reset();
    }
}

void eval_avg(float *RESTRICT DataList, int datalen, float &averagePlus,
              float &averageNeg, float &max, float &min, bool multiThread)
{
    // find absolute mean
    int countP = 0, countN = 0;
    double averaP = 0.0,
           averaN = 0.0; // use double precision for large summations

    float thres =
        5.f; // different fom zero to take into account only data large enough
    max = 0.f;
    min = 0.f;

#ifdef _OPENMP
#pragma omp parallel if (multiThread)
#endif
    {
        float lmax = 0.f, lmin = 0.f;
#ifdef _OPENMP
#pragma omp for reduction(+ : averaP, averaN, countP, countN) nowait
#endif

        for (int i = 0; i < datalen; i++) {
            if (DataList[i] >= thres) {
                averaP += DataList[i];

                if (DataList[i] > lmax) {
                    lmax = DataList[i];
                }

                countP++;
            } else if (DataList[i] < -thres) {
                averaN += DataList[i];

                if (DataList[i] < lmin) {
                    lmin = DataList[i];
                }

                countN++;
            }
        }

#ifdef _OPENMP
#pragma omp critical
#endif
        {
            max = max > lmax ? max : lmax;
            min = min < lmin ? min : lmin;
        }
    }

    if (countP > 0) {
        averagePlus = averaP / countP;
    } else {
        averagePlus = 0;
    }

    if (countN > 0) {
        averageNeg = averaN / countN;
    } else {
        averageNeg = 0;
    }
}

void eval_sigma(float *RESTRICT DataList, int datalen, float averagePlus,
                float averageNeg, float &sigmaPlus, float &sigmaNeg,
                bool multiThread)
{
    int countP = 0, countN = 0;
    double variP = 0.0,
           variN = 0.0; // use double precision for large summations
    float thres =
        5.f; // different fom zero to take into account only data large enough

#ifdef _OPENMP
#pragma omp parallel for reduction(+ : variP, variN, countP,                   \
                                       countN) if (multiThread)
#endif
    for (int i = 0; i < datalen; i++) {
        if (DataList[i] >= thres) {
            variP += SQR(DataList[i] - averagePlus);
            countP++;
        } else if (DataList[i] <= -thres) {
            variN += SQR(DataList[i] - averageNeg);
            countN++;
        }
    }

    if (countP > 0) {
        sigmaPlus = sqrt(variP / countP);
    } else {
        sigmaPlus = 0;
    }

    if (countN > 0) {
        sigmaNeg = sqrt(variN / countN);
    } else {
        sigmaNeg = 0;
    }
}

void eval_level(float **wl, int level, int W_L, int H_L, float *mean,
                float *meanN, float *sigma, float *sigmaN, float *MaxP,
                float *MaxN, bool multiThread)
{
    float avLP[4], avLN[4];
    float maxL[4], minL[4];
    float sigP[4], sigN[4];
    float AvL, AvN, SL, SN, maxLP, maxLN;

    for (int dir = 1; dir < 4; dir++) {
        eval_avg(wl[dir], W_L * H_L, avLP[dir], avLN[dir], maxL[dir], minL[dir],
                 multiThread);
        eval_sigma(wl[dir], W_L * H_L, avLP[dir], avLN[dir], sigP[dir],
                   sigN[dir], multiThread);
    }

    AvL = 0.f;
    AvN = 0.f;
    SL = 0.f;
    SN = 0.f;
    maxLP = 0.f;
    maxLN = 0.f;

    for (int dir = 1; dir < 4; dir++) {
        AvL += avLP[dir];
        AvN += avLN[dir];
        SL += sigP[dir];
        SN += sigN[dir];
        maxLP += maxL[dir];
        maxLN += minL[dir];
    }

    AvL /= 3;
    AvN /= 3;
    SL /= 3;
    SN /= 3;
    maxLP /= 3;
    maxLN /= 3;

    mean[level] = AvL;
    meanN[level] = AvN;
    sigma[level] = SL;
    sigmaN[level] = SN;
    MaxP[level] = maxLP;
    MaxN[level] = maxLN;
}

void evaluate_params(wavelet_decomposition &wd, float *mean, float *meanN,
                     float *sigma, float *sigmaN, float *MaxP, float *MaxN,
                     bool multiThread)
{
    int maxlvl = wd.maxlevel();

    for (int lvl = 0; lvl < maxlvl; lvl++) {
        int Wlvl_L = wd.level_W(lvl);
        int Hlvl_L = wd.level_H(lvl);

        float **wl = wd.level_coeffs(lvl);

        eval_level(wl, lvl, Wlvl_L, Hlvl_L, mean, meanN, sigma, sigmaN, MaxP,
                   MaxN, multiThread);
    }
}

void local_contrast_wavelets(array2D<float> &Y,
                             const LocalContrastParams::Region &params,
                             double scale, bool multiThread)
{
    const int W = Y.width();
    const int H = Y.height();

    int wavelet_level = 7;
    int dim = min(W, H);
    while ((1 << wavelet_level) >= dim && wavelet_level > 1) {
        --wavelet_level;
    }
    int skip = scale;
    wavelet_decomposition wd(static_cast<float *>(Y), W, H, wavelet_level, 1,
                             skip);

    // if (wd.memoryAllocationFailed) {
    //     return;
    // }

    const float contrast = params.contrast;
    int maxlvl = wd.maxlevel();

    if (contrast != 0) {
        int W_L = wd.level_W(0);
        int H_L = wd.level_H(0);
        float *wl0 = wd.coeff0;

        float maxh = 2.5f; // amplification contrast above mean
        float maxl = 2.5f; // reduction contrast under mean
        float multL = contrast * (maxl - 1.f) / 100.f + 1.f;
        float multH = contrast * (maxh - 1.f) / 100.f + 1.f;
        double avedbl = 0.0; // use double precision for large summations
        float max0 = 0.f;
        float min0 = FLT_MAX;

#ifdef _OPENMP
#pragma omp parallel for reduction(+ : avedbl) if (multiThread)
#endif
        for (int i = 0; i < W_L * H_L; i++) {
            avedbl += wl0[i];
        }

#ifdef _OPENMP
#pragma omp parallel if (multiThread)
#endif
        {
            float lminL = FLT_MAX;
            float lmaxL = 0.f;

#ifdef _OPENMP
#pragma omp for
#endif
            for (int i = 0; i < W_L * H_L; i++) {
                lminL = min(lminL, wl0[i]);
                lmaxL = max(lmaxL, wl0[i]);
            }

#ifdef _OPENMP
#pragma omp critical
#endif
            {
                min0 = min(min0, lminL);
                max0 = max(max0, lmaxL);
            }
        }

        max0 /= 327.68f;
        min0 /= 327.68f;
        float ave = avedbl / double(W_L * H_L);
        float av = ave / 327.68f;
        // flat luminance gives av == max0 == min0
        float ah = std::abs(av - max0) > 1e-6f ? (multH - 1.f) / (av - max0) : 0.f;
        float bh = 1.f - max0 * ah;
        float al = std::abs(av - min0) > 1e-6f ? (multL - 1.f) / (av - min0) : 0.f;
        float bl = 1.f - min0 * al;

        if (max0 > 0.0) {
#ifdef _OPENMP
#pragma omp parallel for if (multiThread)
#endif
            for (int i = 0; i < W_L * H_L; i++) {
                if (wl0[i] < 32768.f) {
                    float prov;

                    if (wl0[i] > ave) {
                        float kh = ah * (wl0[i] / 327.68f) + bh;
                        prov = wl0[i];
                        wl0[i] = ave + kh * (wl0[i] - ave);
                    } else {
                        float kl = al * (wl0[i] / 327.68f) + bl;
                        prov = wl0[i];
                        wl0[i] = ave - kl * (ave - wl0[i]);
                    }

                    float diflc = wl0[i] - prov;
                    wl0[i] = prov + diflc;
                }
            }
        }
    }

    float mean[10];
    float meanN[10];
    float sigma[10];
    float sigmaN[10];
    float MaxP[10];
    float MaxN[10];
    evaluate_params(wd, mean, meanN, sigma, sigmaN, MaxP, MaxN, multiThread);

    WavOpacityCurveWL curve;
    if (params.curve.empty() || params.curve[0] == art::utils::FCT_Linear) {
        LocalContrastParams::Region dflt;
        curve.Set(dflt.curve);
    } else {
        curve.Set(params.curve);
    }

    for (int dir = 1; dir < 4; dir++) {
        for (int level = 0; level < maxlvl; ++level) {
            int W_L = wd.level_W(level);
            int H_L = wd.level_H(level);
            float **wl = wd.level_coeffs(level);

            if (MaxP[level] > 0.f && mean[level] != 0.f &&
                sigma[level] != 0.f) {
                float insigma = 0.666f;          // SD
                float logmax = log(MaxP[level]); // log Max
                float rapX = (mean[level] + sigma[level]) /
                             MaxP[level]; // rapport between sD / max
                float inx = log(insigma);
                float iny = log(rapX);
                float rap = std::abs(iny) > 1e-6f ? inx / iny : 1.f; // koef; iny == 0 when mean+sigma == max
                float asig = 0.166f / sigma[level];
                float bsig = 0.5f - asig * mean[level];
                float amean = 0.5f / mean[level];

#ifdef _OPENMP
#pragma omp parallel for if (multiThread)
                // schedule(dynamic, W_L * 16) if (multiThread)
#endif
                for (int i = 0; i < W_L * H_L; i++) {
                    float absciss;
                    float &val = wl[dir][i];

                    if (std::isnan(val)) { // ALB -- TODO: this can happen in
                                           // wavelet_decomposition, find out
                                           // why
                        continue;
                    }

                    if (fabsf(val) >= (mean[level] + sigma[level])) { // for max
                        float valcour = xlogf(fabsf(val));
                        float valc = valcour - logmax;
                        float vald = valc * rap;
                        absciss = xexpf(vald);
                    } else if (fabsf(val) >= mean[level]) {
                        absciss = asig * fabsf(val) + bsig;
                    } else {
                        absciss = amean * fabsf(val);
                    }

                    float kc = curve[absciss * 500.f] - 0.5f;
                    float reduceeffect = kc <= 0.f ? 1.f : 1.5f;

                    float kinterm = 1.f + reduceeffect * kc;
                    kinterm = kinterm <= 0.f ? 0.01f : kinterm;

                    val *= kinterm;
                }
            }
        }
    }

    wd.reconstruct(static_cast<float *>(Y), 1.f);
}

#ifdef ART_USE_VULKAN

struct LabLPC {
    float ws0[4], ws1[4], ws2[4];
    unsigned int w, h, stride, plane;
    int mode;
    unsigned int put, has_blend;
};

struct LcStats1PC {
    unsigned int w, h, offset, outBase, mode;
    float avgP, avgN;
};

struct LcStats2PC {
    unsigned int groups, bands;
};

struct LcLLPC {
    unsigned int w, h;
    float ave, ah, bh, al, bl;
};

struct LcCoefPC {
    unsigned int w, h, offset, has_curve;
    float mean, meansig, logmax, rap, asig, bsig, amean;
};

// WavOpacityCurveWL::Set(points) as a plain table: empty when the curve is
// the identity or missing, else its 501 samples
std::vector<float> opacity_curve_lut(const std::vector<double> &pts)
{
    std::vector<float> lut;
    if (!pts.empty() && pts[0] > art::utils::FCT_Linear &&
        pts[0] < art::utils::FCT_Unchanged) {
        FlatCurve c(pts, false, CURVES_MIN_POLY_POINTS / 2);
        c.setIdentityValue(0.);
        if (!c.isIdentity()) {
            lut.resize(501);
            for (int i = 0; i < 501; ++i) {
                lut[i] = c.getVal(double(i) / 500.);
            }
        }
    }
    return lut;
}

bool lab_l(gpu::StageRun &run, Imagefloat::Mode mode, gpu::Buffer &L,
           bool put)
{
    const TMatrix ws = ICCStore::getInstance()->workingSpaceMatrix(
        run.colorSpace());
    const gpu::ImageLayout &l = run.layout();
    LabLPC pc;
    for (int i = 0; i < 3; ++i) {
        pc.ws0[i] = ws[0][i];
        pc.ws1[i] = ws[1][i];
        pc.ws2[i] = ws[2][i];
    }
    pc.ws0[3] = pc.ws1[3] = pc.ws2[3] = 0.f;
    pc.w = l.w;
    pc.h = l.h;
    pc.stride = l.stride;
    pc.plane = l.plane;
    pc.mode = gpu::modeCode(mode);
    pc.put = put ? 1u : 0u;
    pc.has_blend = 0u;
    std::vector<gpu::Pass::Binding> b{gpu::Pass::Binding(&run.image(), put),
                                      gpu::Pass::Binding(&L, !put),
                                      gpu::Pass::Binding(&L, false)};
    gpu::Pass *p = run.reserve(1);
    return p && p->dispatch2D("st_lab_l", b, &pc, sizeof(pc), l.w, l.h);
}

/* lc_stats1 over every band in `bands` (pointer, float offset), then
 * lc_stats2; on return `out` holds six values per band (see lc_stats1.comp) */
bool band_stats(gpu::StageRun &run,
                const std::vector<std::pair<gpu::Buffer *, size_t>> &bands,
                int w, int h, unsigned int mode, const std::vector<float> &avgP,
                const std::vector<float> &avgN, std::vector<float> &out)
{
    gpu::PoolScope scope(run.pool());
    const unsigned int lx = run.context().caps().preferred_local_size[0];
    const unsigned int ly = run.context().caps().preferred_local_size[1];
    const unsigned int groups = ((w + lx - 1) / lx) * ((h + ly - 1) / ly);
    const size_t nb = bands.size();
    gpu::Buffer *part = run.scratch(nb * groups * 6);
    gpu::Buffer *res = run.scratch(nb * 6);
    if (!part || !res) {
        return false;
    }
    for (size_t i = 0; i < nb; ++i) {
        LcStats1PC pc{unsigned(w), unsigned(h), unsigned(bands[i].second),
                      unsigned(i * groups), mode,
                      avgP.empty() ? 0.f : avgP[i],
                      avgN.empty() ? 0.f : avgN[i]};
        std::vector<gpu::Pass::Binding> b{
            gpu::Pass::Binding(bands[i].first, false),
            gpu::Pass::Binding(part, true)};
        gpu::Pass *p = run.reserve(1);
        if (!p || !p->dispatch2D("lc_stats1", b, &pc, sizeof(pc), w, h)) {
            return false;
        }
    }
    LcStats2PC pc{groups, unsigned(nb)};
    std::vector<gpu::Pass::Binding> b{gpu::Pass::Binding(part, false),
                                      gpu::Pass::Binding(res, true)};
    gpu::Pass *p = run.reserve(1);
    if (!p || !p->dispatch1D("lc_stats2", b, &pc, sizeof(pc), nb * 256)) {
        return false;
    }
    out.resize(nb * 6);
    return run.flush() && run.download(*res, out.data(), out.size());
}

unsigned int as_count(float f)
{
    unsigned int u;
    std::memcpy(&u, &f, sizeof(u));
    return u;
}

// local_contrast_wavelets() on the device, L in and out
bool local_contrast_gpu(gpu::StageRun &run, gpu::Buffer &L,
                        const LocalContrastParams::Region &params,
                        double scale)
{
    const int W = run.width();
    const int H = run.height();

    int wavelet_level = 7;
    const int dim = min(W, H);
    while ((1 << wavelet_level) >= dim && wavelet_level > 1) {
        --wavelet_level;
    }
    const int skip = scale;

    gpu::PoolScope scope(run.pool());
    gpu::ops::WaveletBandsGPU bands;
    gpu::Buffer *ll = nullptr;
    int llW = 0, llH = 0;
    gpu::Pass *p = run.reserve(3 * wavelet_level);
    if (!p ||
        !gpu::ops::waveletDecompose(run.context(), *p, run.pool(), L, W, H,
                                    wavelet_level, bands, ll, llW, llH,
                                    skip)) {
        return false;
    }
    const int maxlvl = bands.levels;
    const int bw = bands.w;
    const int bh = bands.h;
    const size_t bandFloats = size_t(bw) * bh;

    const float contrast = params.contrast;
    if (contrast != 0) {
        std::vector<float> st;
        gpu::Buffer *mm = run.scratch(2);
        if (!mm || !gpu::minMax(run, *ll, llW, llH, *mm) ||
            !band_stats(run, {{ll, 0}}, llW, llH, 2, {}, {}, st)) {
            return false;
        }
        unsigned int mmv[2];
        if (!run.download(*mm, reinterpret_cast<float *>(mmv), 2)) {
            return false;
        }
        const float maxh = 2.5f;
        const float maxl = 2.5f;
        const float multL = contrast * (maxl - 1.f) / 100.f + 1.f;
        const float multH = contrast * (maxh - 1.f) / 100.f + 1.f;
        float max0 = std::max(0.f, gpu::decodeOrdered(mmv[1]));
        float min0 = std::min(FLT_MAX, gpu::decodeOrdered(mmv[0]));
        max0 /= 327.68f;
        min0 /= 327.68f;
        const float ave = double(st[0]) / double(llW * llH);
        const float av = ave / 327.68f;
        const float ah =
            std::abs(av - max0) > 1e-6f ? (multH - 1.f) / (av - max0) : 0.f;
        const float bh_ = 1.f - max0 * ah;
        const float al =
            std::abs(av - min0) > 1e-6f ? (multL - 1.f) / (av - min0) : 0.f;
        const float bl = 1.f - min0 * al;
        if (max0 > 0.0) {
            LcLLPC pc{unsigned(llW), unsigned(llH), ave, ah, bh_, al, bl};
            std::vector<gpu::Pass::Binding> b{gpu::Pass::Binding(ll, true)};
            p = run.reserve(1);
            if (!p || !p->dispatch2D("lc_ll", b, &pc, sizeof(pc), llW, llH)) {
                return false;
            }
        }
    }

    // evaluate_params: bands ordered direction-major, dir 1..3 (hi1..hi3)
    std::vector<std::pair<gpu::Buffer *, size_t>> all;
    gpu::Buffer *hi[3] = {bands.hi1, bands.hi2, bands.hi3};
    for (int d = 0; d < 3; ++d) {
        for (int lvl = 0; lvl < maxlvl; ++lvl) {
            all.push_back({hi[d], lvl * bandFloats});
        }
    }
    const size_t nb = all.size();
    std::vector<float> s1, s2;
    if (!band_stats(run, all, bw, bh, 0, {}, {}, s1)) {
        return false;
    }
    std::vector<float> avP(nb), avN(nb), mxP(nb), mnN(nb);
    for (size_t i = 0; i < nb; ++i) {
        const unsigned int cp = as_count(s1[i * 6 + 1]);
        const unsigned int cn = as_count(s1[i * 6 + 4]);
        avP[i] = cp > 0 ? double(s1[i * 6 + 0]) / cp : 0.f;
        avN[i] = cn > 0 ? double(s1[i * 6 + 3]) / cn : 0.f;
        mxP[i] = s1[i * 6 + 2];
        mnN[i] = s1[i * 6 + 5];
    }
    if (!band_stats(run, all, bw, bh, 1, avP, avN, s2)) {
        return false;
    }
    std::vector<float> mean(maxlvl), sigma(maxlvl), MaxP(maxlvl);
    for (int lvl = 0; lvl < maxlvl; ++lvl) {
        float AvL = 0.f, SL = 0.f, maxLP = 0.f;
        for (int d = 0; d < 3; ++d) {
            const size_t i = d * maxlvl + lvl;
            const unsigned int cp = as_count(s2[i * 6 + 1]);
            const float sigP = cp > 0 ? std::sqrt(double(s2[i * 6 + 0]) / cp)
                                      : 0.f;
            AvL += avP[i];
            SL += sigP;
            maxLP += mxP[i];
        }
        mean[lvl] = AvL / 3;
        sigma[lvl] = SL / 3;
        MaxP[lvl] = maxLP / 3;
    }

    std::vector<float> curve;
    if (params.curve.empty() || params.curve[0] == art::utils::FCT_Linear) {
        LocalContrastParams::Region dflt;
        curve = opacity_curve_lut(dflt.curve);
    } else {
        curve = opacity_curve_lut(params.curve);
    }
    gpu::Buffer *cbuf = curve.empty() ? run.scratch(1) : run.upload(curve);
    if (!cbuf) {
        return false;
    }

    for (int d = 0; d < 3; ++d) {
        for (int lvl = 0; lvl < maxlvl; ++lvl) {
            if (!(MaxP[lvl] > 0.f && mean[lvl] != 0.f && sigma[lvl] != 0.f)) {
                continue;
            }
            const float insigma = 0.666f;
            const float logmax = std::log(MaxP[lvl]);
            const float rapX = (mean[lvl] + sigma[lvl]) / MaxP[lvl];
            const float inx = std::log(insigma);
            const float iny = std::log(rapX);
            const float rap = std::abs(iny) > 1e-6f ? inx / iny : 1.f;
            const float asig = 0.166f / sigma[lvl];
            const float bsig = 0.5f - asig * mean[lvl];
            const float amean = 0.5f / mean[lvl];
            LcCoefPC pc{unsigned(bw), unsigned(bh),
                        unsigned(lvl * bandFloats), curve.empty() ? 0u : 1u,
                        mean[lvl], mean[lvl] + sigma[lvl], logmax, rap, asig,
                        bsig, amean};
            std::vector<gpu::Pass::Binding> b{gpu::Pass::Binding(hi[d], true),
                                              gpu::Pass::Binding(cbuf, false)};
            p = run.reserve(1);
            if (!p || !p->dispatch2D("lc_coef", b, &pc, sizeof(pc), bw, bh)) {
                return false;
            }
        }
    }

    p = run.reserve(3 * maxlvl);
    return p && gpu::ops::waveletReconstruct(run.context(), *p, run.pool(),
                                             bands, ll, llW, llH, L, W, H,
                                             skip);
}

bool local_contrast_gpu(Imagefloat *rgb, const LocalContrastParams &lc,
                        double scale, gpu::Context *ctx, gpu::BufferPool *pool)
{
    gpu::StageRun run(rgb, ctx, pool, "localContrast");
    if (!run.ok()) {
        return false;
    }
    const Imagefloat::Mode mode = rgb->mode();
    gpu::Buffer *L = run.plane();
    if (!L || !lab_l(run, mode, *L, false)) {
        return false;
    }
    for (size_t i = 0; i < lc.regions.size(); ++i) {
        if (lc.masks[i].enabled &&
            !local_contrast_gpu(run, *L, lc.regions[i], scale)) {
            return false;
        }
    }
    return lab_l(run, mode, *L, true) && run.commit(Imagefloat::Mode::LAB);
}

#endif // ART_USE_VULKAN

} // namespace

bool ImProcFunctions::localContrast(Imagefloat *rgb)
{
    PlanarWhateverData<float> *editWhatever = nullptr;
    art::utils::EditUniqueID eid = pipetteBuffer ? pipetteBuffer->getEditID() : art::utils::EUID_None;

    if ((eid == art::utils::EUID_Masks_H2 || eid == art::utils::EUID_Masks_C2 ||
         eid == art::utils::EUID_Masks_L2) &&
        pipetteBuffer->getDataProvider()
                ->getCurrSubscriber()
                ->getPipetteBufferType() == art::utils::BT_SINGLEPLANE_FLOAT) {
        editWhatever = pipetteBuffer->getSinglePlaneBuffer();
    }

    if (params->localContrast.enabled && !editWhatever &&
        eid != art::utils::EUID_Masks_DE2 &&
        (params->localContrast.showMask < 0 ||
         cur_pipeline != Pipeline::PREVIEW) &&
        masksAreTrivial(params->localContrast.masks, linked_mask_mgr_,
                        "localcontrast")) {
#ifdef ART_USE_VULKAN
        if (local_contrast_gpu(rgb, params->localContrast, scale,
                               getGPUContext(), getGPUPool())) {
            return false;
        }
#endif
    }
    if (!params->localContrast.enabled && eid == art::utils::EUID_None) {
        return false;
    }
    rgb->syncCpuForWrite();

    if (eid == art::utils::EUID_Masks_DE2) {
        if (getDeltaEColor(rgb, deltaE.x, deltaE.y, offset_x, offset_y,
                           full_width, full_height, scale, deltaE.size,
                           deltaE.L, deltaE.C, deltaE.H)) {
            deltaE.ok = true;
        }
    }

    if (params->localContrast.enabled) {
        rgb->setMode(Imagefloat::Mode::LAB, multiThread);

        if (editWhatever) {
            MasksEditID id = static_cast<MasksEditID>(int(eid) - art::utils::EUID_Masks_H2);
            fillPipetteMasks(rgb, editWhatever, id, multiThread);
        }

        int n = params->localContrast.regions.size();
        int show_mask_idx = params->localContrast.showMask;
        if (show_mask_idx >= n ||
            (cur_pipeline !=
             Pipeline::PREVIEW /*&& cur_pipeline != Pipeline::OUTPUT*/)) {
            show_mask_idx = -1;
        }
        std::vector<array2D<float>> mask(n);
        if (!generateMasks(
                rgb, "localcontrast", linked_mask_mgr_,
                params->localContrast.masks, offset_x, offset_y, full_width,
                full_height, scale, multiThread, show_mask_idx, &mask, nullptr,
                cur_pipeline == Pipeline::NAVIGATOR ? plistener : nullptr)) {
            return true; // show mask is active, nothing more to do
        }

        const int W = rgb->getWidth();
        const int H = rgb->getHeight();

        array2D<float> L(W, H, rgb->g.ptrs);

        for (int i = 0; i < n; ++i) {
            if (!params->localContrast.masks[i].enabled) {
                continue;
            }

            auto &r = params->localContrast.regions[i];
            local_contrast_wavelets(L, r, scale, multiThread);
            const auto &blend = mask[i];
#ifdef _OPENMP
#pragma omp parallel for if (multiThread)
#endif
            for (int y = 0; y < H; ++y) {
                for (int x = 0; x < W; ++x) {
                    float l = rgb->g(y, x);
                    rgb->g(y, x) = intp(blend[y][x], L[y][x], l);
                    L[y][x] = rgb->g(y, x);
                }
            }
        }
    } else if (editWhatever) {
        editWhatever->fill(0.f);
    }

    return false;
}

}} // namespace art::engine
