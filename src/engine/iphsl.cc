/* -*- C++ -*-
 *
 *  This file is part of ART.
 *
 *  Copyright (c) 2019-2020 Alberto Griggio <alberto.griggio@gmail.com>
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

#include "array2D.h"
#include "color.h"
#include "curves.h"
#include "guidedfilter.h"
#include "improcfun.h"
#include "gpu/stage.h"

namespace art { namespace engine {

namespace {

#ifdef ART_USE_VULKAN

struct HslPC {
    unsigned int w, h, stride, plane;
    int mode;
    unsigned int step;
    float ws0, ws1, ws2;
};

// 65536 samples of c over [0, range]; see hsl_eq.comp
std::vector<float> curve_table(const FlatCurve &c, double range = 1.0)
{
    std::vector<float> t(65536);
    for (int i = 0; i < 65536; ++i) {
        t[i] = c.getVal(range * double(i) / 65535.0);
    }
    return t;
}

/* hslEqualizer() on the device, in the CPU's order: saturation, then
 * lightness (which changes the guide of the hue step), then hue. */
bool hsl_equalizer_gpu(Imagefloat *img, const FlatCurve &hcurve,
                       const FlatCurve &scurve, const FlatCurve &lcurve,
                       float smooth, double scale, gpu::Context *ctx,
                       gpu::BufferPool *pool)
{
    gpu::StageRun run(img, ctx, pool, "hslEqualizer");
    if (!run.ok() || !gpu::rgbOrYuv(img->mode())) {
        return false;
    }
    const int W = run.width();
    const int H = run.height();
    const gpu::ImageLayout &l = run.layout();
    gpu::Buffer *Y = run.plane();
    gpu::Buffer *Hp = run.plane();
    gpu::Buffer *S = run.plane();
    gpu::Buffer *mask = run.plane();
    gpu::Buffer *dummy = run.scratch(4);
    if (!Y || !Hp || !S || !mask || !dummy) {
        return false;
    }
    const auto step = [&](unsigned int st, gpu::Buffer *lut,
                          gpu::Buffer *coeff) -> bool {
        HslPC pc{l.w, l.h, l.stride, l.plane, gpu::modeCode(img->mode()), st,
                 run.lumaRow()[0], run.lumaRow()[1], run.lumaRow()[2]};
        std::vector<gpu::Pass::Binding> b{
            gpu::Pass::Binding(&run.image(), st == 5),
            gpu::Pass::Binding(Y, true), gpu::Pass::Binding(Hp, true),
            gpu::Pass::Binding(S, true), gpu::Pass::Binding(mask, true),
            gpu::Pass::Binding(lut ? lut : dummy, false),
            gpu::Pass::Binding(coeff ? coeff : dummy, false)};
        gpu::Pass *p = run.reserve(1);
        return p && p->dispatch2D("hsl_eq", b, &pc, sizeof(pc), W, H);
    };
    // mask = curve(hue), smoothed with the luminance as the guide
    const auto make_mask = [&](const FlatCurve &c, int radius,
                               float eps) -> bool {
        gpu::Buffer *lut = run.upload(curve_table(c));
        return lut && step(1, lut, nullptr) &&
               (radius <= 0 ||
                gpu::guidedFilter(run, *Y, *mask, *mask, W, H, radius, eps));
    };

    if (!step(0, nullptr, nullptr)) {
        return false;
    }
    if (!scurve.isIdentity()) {
        const FlatCurve coeff({art::utils::FCT_MinMaxCPoints, 0.25, 0.0, 0.5,
                               0.18, 1, 1, 0, 0.35});
        gpu::Buffer *cl = run.upload(curve_table(coeff, 8.0));
        if (!cl || !make_mask(scurve, 4 / scale * smooth + 0.5, 0.001f) ||
            !step(2, nullptr, cl)) {
            return false;
        }
    }
    if (!lcurve.isIdentity() &&
        (!make_mask(lcurve, 25 / scale * smooth + 0.5, 0.0001f) ||
         !step(3, nullptr, nullptr))) {
        return false;
    }
    if (!hcurve.isIdentity() &&
        (!make_mask(hcurve, 4 / scale * smooth + 0.5, 0.001f) ||
         !step(4, nullptr, nullptr))) {
        return false;
    }
    return step(5, nullptr, nullptr) && run.commit(Imagefloat::Mode::YUV);
}

#endif // ART_USE_VULKAN

} // namespace

void ImProcFunctions::hslEqualizer(Imagefloat *img)
{
    PlanarWhateverData<float> *editWhatever = nullptr;
    art::utils::EditUniqueID eid = pipetteBuffer ? pipetteBuffer->getEditID() : art::utils::EUID_None;
    if ((eid == art::utils::EUID_HSL_H || eid == art::utils::EUID_HSL_S || eid == art::utils::EUID_HSL_V) &&
        pipetteBuffer->getDataProvider()
                ->getCurrSubscriber()
                ->getPipetteBufferType() == art::utils::BT_SINGLEPLANE_FLOAT) {
        editWhatever = pipetteBuffer->getSinglePlaneBuffer();
    }

    if (!params->hsl.enabled) {
        if (editWhatever) {
            editWhatever->fill(0.f);
        }
        return;
    }

    {
        const FlatCurve hc(params->hsl.hCurve, true,
                           CURVES_MIN_POLY_POINTS / scale);
        const FlatCurve sc(params->hsl.sCurve, true,
                           CURVES_MIN_POLY_POINTS / scale);
        const FlatCurve lc(params->hsl.lCurve, true,
                           CURVES_MIN_POLY_POINTS / scale);
        const float sm =
            std::pow(10.f, LIM01(params->hsl.smoothing / 10.f)) - 1.f;
#ifdef ART_USE_VULKAN
        if (!editWhatever &&
            hsl_equalizer_gpu(img, hc, sc, lc, sm, scale, getGPUContext(),
                              getGPUPool())) {
            return;
        }
#endif
    }
    img->syncCpuForWrite();
    img->setMode(Imagefloat::Mode::YUV, multiThread);
    img->normalizeFloatTo1(multiThread);

    const int W = img->getWidth();
    const int H = img->getHeight();

    array2D<float> mask(W, H);

    FlatCurve hcurve(params->hsl.hCurve, true, CURVES_MIN_POLY_POINTS / scale);
    FlatCurve scurve(params->hsl.sCurve, true, CURVES_MIN_POLY_POINTS / scale);
    FlatCurve lcurve(params->hsl.lCurve, true, CURVES_MIN_POLY_POINTS / scale);

    array2D<float> Y(W, H, img->g.ptrs, ARRAY2D_BYREFERENCE);
    const float pi2 = 2.f * RT_PI_F;

    const auto hue01 = [=](float h) -> float {
        float v = h / pi2;
        if (v < 0.f) {
            return 1.f + v;
        } else if (v > 1.f) {
            return v - 1.f;
        } else {
            return v;
        }
    };

    const auto tolin = [](float y, float base) -> float {
        float v = (y - 0.5f) * 2.f;
        return SGN(v) * LIM01(xlog2lin(std::abs(v), base));
    };

    if (editWhatever) {
#ifdef _OPENMP
#pragma omp parallel for if (multiThread)
#endif
        for (int y = 0; y < H; ++y) {
            for (int x = 0; x < W; ++x) {
                float h, s;
                Color::yuv2hsl(img->b(y, x), img->r(y, x), h, s);
                editWhatever->v(y, x) = hue01(h);
            }
        }
    }

    const float smooth =
        std::pow(10.f, LIM01(params->hsl.smoothing / 10.f)) - 1.f;

#ifdef _OPENMP
#pragma omp parallel for if (multiThread)
#endif
    for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) {
            float h, s;
            float u = img->b(y, x);
            float v = img->r(y, x);
            Color::yuv2hsl(u, v, h, s);
            img->r(y, x) = h;
            img->b(y, x) = s;
        }
    }

    if (!scurve.isIdentity()) {
#ifdef _OPENMP
#pragma omp parallel for if (multiThread)
#endif
        for (int y = 0; y < H; ++y) {
            for (int x = 0; x < W; ++x) {
                float h = img->r(y, x);
                float f = scurve.getVal(hue01(h));
                mask[y][x] = f;
            }
        }

        const int radius = 4 / scale * smooth + 0.5;
        constexpr float eps = 0.001;
        if (radius > 0) {
            guidedFilter(Y, mask, mask, radius, eps, multiThread);
        }

        FlatCurve coeff(
            {art::utils::FCT_MinMaxCPoints, 0.25, 0.0, 0.5, 0.18, 1, 1, 0, 0.35});

#ifdef _OPENMP
#pragma omp parallel for if (multiThread)
#endif
        for (int y = 0; y < H; ++y) {
            for (int x = 0; x < W; ++x) {
                float f = tolin(mask[y][x], 2.f); // 10.f);
                // float s = LIM01(img->b(y, x) * 4.f);
                // img->b(y, x) *= 1.f + (f >= 0.f ? pow_F(s, 1.8f) :
                // pow_F(s, 1.f/1.8f)) * f;
                float s = 1.f + (f < 0 ? coeff.getVal(img->b(y, x))
                                       : 1.f - coeff.getVal(img->b(y, x)));
                img->b(y, x) *= 1.f + SGN(f) * pow_F(LIM01(std::abs(f)), s);
            }
        }
    }

    if (!lcurve.isIdentity()) {
#ifdef _OPENMP
#pragma omp parallel for if (multiThread)
#endif
        for (int y = 0; y < H; ++y) {
            for (int x = 0; x < W; ++x) {
                float h = img->r(y, x);
                float f = lcurve.getVal(hue01(h));
                mask[y][x] = f;
            }
        }

        const int radius = 25 / scale * smooth + 0.5;
        constexpr float eps = 0.0001;
        if (radius > 0) {
            guidedFilter(Y, mask, mask, radius, eps, multiThread);
        }

#ifdef _OPENMP
#pragma omp parallel for if (multiThread)
#endif
        for (int y = 0; y < H; ++y) {
            for (int x = 0; x < W; ++x) {
                float f = 1.f + tolin(mask[y][x], 10.f);
                img->g(y, x) *= f;
            }
        }
    }

    if (!hcurve.isIdentity()) {
#ifdef _OPENMP
#pragma omp parallel for if (multiThread)
#endif
        for (int y = 0; y < H; ++y) {
            for (int x = 0; x < W; ++x) {
                float h = img->r(y, x);
                float f = hcurve.getVal(hue01(h));
                mask[y][x] = f;
            }
        }

        const int radius = 4 / scale * smooth + 0.5;
        constexpr float eps = 0.001;
        if (radius > 0) {
            guidedFilter(Y, mask, mask, radius, eps, multiThread);
        }

#ifdef _OPENMP
#pragma omp parallel for if (multiThread)
#endif
        for (int y = 0; y < H; ++y) {
            for (int x = 0; x < W; ++x) {
                float h = img->r(y, x);
                float f = tolin(mask[y][x], 32.f) * RT_PI_F;
                h += f;
                img->r(y, x) = h;
            }
        }
    }

#ifdef _OPENMP
#pragma omp parallel for if (multiThread)
#endif
    for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) {
            float h = img->r(y, x);
            float s = img->b(y, x);
            float u, v;
            Color::hsl2yuv(h, s, u, v);
            img->b(y, x) = u;
            img->r(y, x) = v;
        }
    }

    img->normalizeFloatTo65535(multiThread);
}

}} // namespace art::engine
