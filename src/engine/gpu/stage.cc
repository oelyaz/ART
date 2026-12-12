/* -*- C++ -*-
 *
 *  This file is part of ART.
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

#include "stage.h"
#include "../gauss.h"
#include "../guidedfilter.h"
#include "../iccstore.h"

#include <cmath>
#include <cstring>
#include <string>

namespace art { namespace engine { namespace gpu {

namespace {

struct LumaPC {
    unsigned int w, h, stride, plane;
    int mode;
    float scale;
    int has_blend;
    float ws0, ws1, ws2;
};

} // namespace

ImageLayout imageLayout(const Imagefloat *img)
{
    ImageLayout l;
    l.w = unsigned(img->getWidth());
    l.h = unsigned(img->getHeight());
    l.stride = unsigned(img->getRowStride() / sizeof(float));
    l.plane = unsigned(img->getPlaneStride() / sizeof(float));
    return l;
}

void luminanceRow(const Imagefloat *img, float out[3])
{
    const TMatrix ws =
        ICCStore::getInstance()->workingSpaceMatrix(img->colorSpace());
    for (int i = 0; i < 3; ++i) {
        out[i] = float(ws[1][i]);
    }
}

int modeCode(Imagefloat::Mode mode)
{
    switch (mode) {
    case Imagefloat::Mode::RGB:
        return 0;
    case Imagefloat::Mode::YUV:
        return 1;
    case Imagefloat::Mode::LAB:
        return 2;
    default:
        return -1;
    }
}

StageRun::StageRun(Imagefloat *img, Context *ctx, BufferPool *pool,
                   const char *name):
    img_(img), ctx_(ctx), pool_(pool), name_(name), img_buf_(nullptr),
    mark_(pool ? pool->mark() : 0), ok_(false), committed_(false)
{
    if (!img || !ctx || !pool || !available() || !opEnabled(name)) {
        return;
    }
    if (modeCode(img->mode()) < 0) {
        return;
    }
    layout_ = imageLayout(img);
    luminanceRow(img, ws_);
    img_buf_ = img->residency().forRead();
    if (img_buf_) {
        seq_.reset(new PassSeq(*ctx, name));
        ok_ = true;
    }
}

StageRun::~StageRun()
{
    if (pool_) {
        pool_->release(mark_);
    }
}

Buffer *StageRun::plane()
{
    return scratch(size_t(layout_.w) * layout_.h);
}

Buffer *StageRun::scratch(size_t floats)
{
    return pool_->get(floats * sizeof(float));
}

Buffer *StageRun::upload(const float *data, size_t n)
{
    Buffer *b = scratch(n);
    if (!b || !n) {
        return nullptr;
    }
    const size_t bytes = n * sizeof(float);
    /* Never a host write into a pooled buffer: one released by a nested
     * PoolScope may still be bound by dispatches recorded but not yet
     * submitted, which would then read this data instead of theirs.  A small
     * payload is recorded into the command buffer, in order; a large one
     * waits until nothing is pending. */
    if (bytes <= Pass::maxUpdateBytes()) {
        Pass *p = reserve(1);
        return (p && p->updateBuffer(*b, data, 0, bytes)) ? b : nullptr;
    }
    if (!flush() ||
        !uploadToBuffer(*ctx_, &ctx_->stagingPoolForThisThread(), data, bytes,
                        *b, 0, nullptr)) {
        return nullptr;
    }
    return b;
}

bool StageRun::download(Buffer &b, float *out, size_t n)
{
    return downloadFromBuffer(*ctx_, &ctx_->stagingPoolForThisThread(), b, 0,
                              out, n * sizeof(float));
}

bool StageRun::commit(Imagefloat::Mode mode)
{
    if (!ok_ || committed_) {
        return false;
    }
    const bool was_gpu_only = img_->residency().onGPU();
    if (!flush()) {
        if (was_gpu_only) {
            /* The only copy of the pixels was on a device that just failed:
             * nothing left to fall back to. */
            logOnce(std::string("GPU: ") + name_ +
                    " failed with the image GPU-resident; this render is "
                    "invalid and later ones will use the CPU");
        }
        img_->residency().invalidateGPU();
        return false;
    }
    committed_ = true;
    img_->residency().forWrite();
    img_->assignMode(mode);
    return true;
}

bool extractLuminance(Pass &pass, StageRun &run, Imagefloat::Mode mode,
                      Buffer &Y, float scale)
{
    const ImageLayout &l = run.layout();
    LumaPC pc;
    pc.w = l.w;
    pc.h = l.h;
    pc.stride = l.stride;
    pc.plane = l.plane;
    pc.mode = modeCode(mode);
    pc.scale = scale;
    pc.has_blend = 0;
    pc.ws0 = run.lumaRow()[0];
    pc.ws1 = run.lumaRow()[1];
    pc.ws2 = run.lumaRow()[2];
    if (pc.mode < 0 || pc.mode > 1) {
        return false;
    }
    std::vector<Pass::Binding> b;
    b.push_back(Pass::Binding(&run.image(), false));
    b.push_back(Pass::Binding(&Y, true));
    return pass.dispatch2D("st_luma_get", b, &pc, sizeof(pc), l.w, l.h);
}

bool replaceLuminance(Pass &pass, StageRun &run, Imagefloat::Mode mode,
                      Buffer &Y, float scale, Buffer *blend)
{
    const ImageLayout &l = run.layout();
    LumaPC pc;
    pc.w = l.w;
    pc.h = l.h;
    pc.stride = l.stride;
    pc.plane = l.plane;
    pc.mode = modeCode(mode);
    pc.scale = scale;
    pc.has_blend = blend ? 1 : 0;
    pc.ws0 = run.lumaRow()[0];
    pc.ws1 = run.lumaRow()[1];
    pc.ws2 = run.lumaRow()[2];
    if (pc.mode < 0 || pc.mode > 1) {
        return false;
    }
    std::vector<Pass::Binding> b;
    b.push_back(Pass::Binding(&run.image(), true));
    b.push_back(Pass::Binding(&Y, false));
    b.push_back(Pass::Binding(blend ? blend : &Y, false));
    return pass.dispatch2D("st_luma_put", b, &pc, sizeof(pc), l.w, l.h);
}

namespace {

struct PlanePC {
    unsigned int w, h;
};

struct ClampPC {
    unsigned int w, h;
    float lo, hi;
};

} // namespace

bool minMax(StageRun &run, Buffer &src, int W, int H, Buffer &out)
{
    Pass *p = run.reserve(3);
    if (!p || !p->fillBuffer(out, 0xFFFFFFFFu, 0, 4) ||
        !p->fillBuffer(out, 0u, 4, 4)) {
        return false;
    }
    PlanePC pc{unsigned(W), unsigned(H)};
    std::vector<Pass::Binding> b;
    b.push_back(Pass::Binding(&src, false));
    b.push_back(Pass::Binding(&out, true));
    return p->dispatch2D("st_minmax", b, &pc, sizeof(pc), W, H);
}

float decodeOrdered(unsigned int o)
{
    const unsigned int u =
        (o & 0x80000000u) ? (o & 0x7FFFFFFFu) : ~o;
    float f;
    std::memcpy(&f, &u, sizeof(f));
    return f;
}

bool clampPlane(StageRun &run, Buffer &src, Buffer &dst, int W, int H,
                float lo, float hi)
{
    Pass *p = run.reserve(1);
    ClampPC pc{unsigned(W), unsigned(H), lo, hi};
    std::vector<Pass::Binding> b;
    b.push_back(Pass::Binding(&src, false));
    b.push_back(Pass::Binding(&dst, true));
    return p && p->dispatch2D("st_clamp", b, &pc, sizeof(pc), W, H);
}

bool convolveSeparable(StageRun &run, Buffer &a, Buffer &tmp, int W, int H,
                       const std::vector<float> &weights)
{
    if (weights.empty()) {
        return true;
    }
    Buffer *w = run.upload(weights);
    if (!w) {
        return false;
    }
    Pass *p = run.reserve(2);
    return p && ops::gaussianBlurPasses(*p, a, tmp, *w, W, H,
                                        int(weights.size() / 2));
}

std::vector<float> gaussianKernelWeights(float sigma)
{
    constexpr float threshold = 0.005f;
    const int sz = (int(std::floor(1 + 2 * std::sqrt(-2.f * sigma * sigma *
                                                     std::log(threshold)))) +
                    1) | 1;
    const float two_sigma2 = 2.f * sigma * sigma;
    const auto gauss = [two_sigma2](float x) -> float {
        return std::exp(-(x * x) / two_sigma2);
    };
    const auto gauss_integral = [&](float a, float b) -> float {
        return ((b - a) / 6.f) *
               (gauss(a) + 4.f * gauss((a + b) / 2.f) + gauss(b));
    };
    std::vector<float> row(sz);
    const float halfsz = float(sz / 2);
    double sum = 0.0;
    for (int i = 0; i < sz; ++i) {
        const float x = float(i) - halfsz;
        row[i] = gauss_integral(x - 0.5f, x + 0.5f);
        sum += row[i];
    }
    for (auto &v : row) {
        v = float(v / sum);
    }
    return row;
}

bool guidedFilter(StageRun &run, Buffer &guide, Buffer &src, Buffer &dst,
                  int W, int H, int r, float epsilon)
{
    /* The scratch goes back to the pool right away; a later use of the same
     * buffers is ordered after this one by Pass's barriers, which track
     * buffers by identity. */
    PoolScope scope(run.pool());
    Pass *p = run.reserve(7);
    return p && ops::guidedFilterGPU(*p, run.pool(), guide, src, dst, W, H, r,
                                     epsilon);
}

namespace {

struct IirPC {
    unsigned int w, h, vertical, mode;
    float B, b1, b2, b3;
    float M[9];
};

struct Gb3x3PC {
    unsigned int w, h, mode;
    float c0, c1, c2, b0, b1;
};

struct Sep3PC {
    unsigned int w, h, vertical;
    float c0, c1;
};

struct KxkPC {
    unsigned int w, h, mode;
    int R;
};

// calculateYvVFactors (gauss.cc); `sse` picks the normalisation of the
// boundary matrix the SSE passes use, otherwise the scalar double ones'
void iirFactors(double sigma, bool sse, IirPC &pc)
{
    double q;
    if (sigma < 2.5) {
        q = 3.97156 - 4.14554 * std::sqrt(1.0 - 0.26891 * sigma);
    } else {
        q = 0.98711 * sigma - 0.96330;
    }
    const double b0 = 1.57825 + 2.44413 * q + 1.4281 * q * q +
                      0.422205 * q * q * q;
    double b1 = 2.44413 * q + 2.85619 * q * q + 1.26661 * q * q * q;
    double b2 = -1.4281 * q * q - 1.26661 * q * q * q;
    double b3 = 0.422205 * q * q * q;
    const double B = 1.0 - (b1 + b2 + b3) / b0;
    b1 /= b0;
    b2 /= b0;
    b3 /= b0;
    double M[9];
    M[0] = -b3 * b1 + 1.0 - b3 * b3 - b2;
    M[1] = (b3 + b1) * (b2 + b3 * b1);
    M[2] = b3 * (b1 + b3 * b2);
    M[3] = b1 + b3 * b2;
    M[4] = -(b2 - 1.0) * (b2 + b3 * b1);
    M[5] = -(b3 * b1 + b3 * b3 + b2 - 1.0) * b3;
    M[6] = b3 * b1 + b2 + b1 * b1 - b2 * b2;
    M[7] = b1 * b2 + b3 * b2 * b2 - b1 * b3 * b3 - b3 * b3 * b3 - b3 * b2 + b3;
    M[8] = b3 * (b1 + b3 * b2);
    for (int i = 0; i < 9; ++i) {
        if (sse) {
            M[i] *= (1.0 + b2 + (b1 - b3) * b3);
            M[i] /= (1.0 + b1 - b2 + b3) * (1.0 - b1 - b2 - b3);
        } else {
            M[i] /= (1.0 + b1 - b2 + b3) * (1.0 + b2 + (b1 - b3) * b3);
        }
        pc.M[i] = float(M[i]);
    }
    pc.B = float(B);
    pc.b1 = float(b1);
    pc.b2 = float(b2);
    pc.b3 = float(b3);
}

// compute5x5kernel / compute7x7kernel (gauss.cc), laid out as a full
// (2R+1)^2 table.  gauss7x7div/gauss7x7mult weigh the tap at (-2, +1) by
// c21 * c21 instead of c21 (a slip in the CPU code); the table does the same,
// so that the two paths agree.
std::vector<float> kernelTable(float sigma, int R)
{
    const double limit = R == 2 ? 3.0 * 0.84 : 3.0 * 1.15;
    const double temp = -2.f * sigma * sigma;
    const int D = 2 * R + 1;
    std::vector<float> k(D * D, 0.f);
    float sum = 0.f;
    for (int i = -R; i <= R; ++i) {
        for (int j = -R; j <= R; ++j) {
            if (i * i + j * j <= limit * limit) {
                k[(i + R) * D + j + R] = std::exp((i * i + j * j) / temp);
                sum += k[(i + R) * D + j + R];
            }
        }
    }
    for (auto &v : k) {
        v /= sum;
    }
    if (R == 3) {
        const float c21 = k[1 * D + 2];
        k[(-2 + R) * D + (1 + R)] *= c21;
    }
    return k;
}

bool iirPass(StageRun &run, Buffer &src, Buffer &T, Buffer &dst, Buffer *div,
             int W, int H, bool vertical, BlurMode mode, const IirPC &f)
{
    IirPC pc = f;
    pc.w = unsigned(W);
    pc.h = unsigned(H);
    pc.vertical = vertical ? 1u : 0u;
    pc.mode = unsigned(mode);
    std::vector<Pass::Binding> b;
    b.push_back(Pass::Binding(&src, false));
    b.push_back(Pass::Binding(&T, true));
    b.push_back(Pass::Binding(&dst, true));
    b.push_back(Pass::Binding(div ? div : &src, false));
    Pass *p = run.reserve(1);
    return p && p->dispatch1D("gb_iir", b, &pc, sizeof(pc),
                              vertical ? size_t(W) : size_t(H));
}

} // namespace

bool gaussianBlur(StageRun &run, Buffer &src, Buffer &dst, int W, int H,
                  double sigma, BlurMode mode, Buffer *div)
{
    constexpr double GAUSS_SKIP = 0.25;
    constexpr double GAUSS_3X3_LIMIT = 0.6;
    constexpr double GAUSS_5X5_LIMIT = 0.84;
    constexpr double GAUSS_7X7_LIMIT = 1.15;
    constexpr double GAUSS_DOUBLE = 25.0;

    if (W < 4 || H < 4 || (mode == BlurMode::DIV && !div)) {
        return false;
    }
    const bool same = &src == &dst;
    PoolScope scope(run.pool());

    if (sigma < GAUSS_SKIP) {
        if (same) {
            return true;
        }
        Pass *p = run.reserve(1);
        return p && p->copyBuffer(src, dst, 0, 0, size_t(W) * H * sizeof(float));
    }

    if (sigma < GAUSS_3X3_LIMIT) {
        if (!same) {
            const double c0 = 1.0;
            const double c1 = std::exp(-0.5 * (1.0 / sigma) * (1.0 / sigma));
            const double c2 = std::exp(-(1.0 / sigma) * (1.0 / sigma));
            const double sum = c0 + 4.0 * (c1 + c2);
            double b1 = std::exp(-1.0 / (2.0 * sigma * sigma));
            const double bsum = 2.0 * b1 + 1.0;
            b1 /= bsum;
            const double b0 = 1.0 / bsum;
            Gb3x3PC pc{unsigned(W), unsigned(H), unsigned(mode),
                       float(c0 / sum), float(c1 / sum), float(c2 / sum),
                       float(b0), float(b1)};
            std::vector<Pass::Binding> b;
            b.push_back(Pass::Binding(&src, false));
            b.push_back(Pass::Binding(&dst, true));
            b.push_back(Pass::Binding(div ? div : &src, false));
            Pass *p = run.reserve(1);
            return p && p->dispatch2D("gb_3x3", b, &pc, sizeof(pc), W, H);
        }
        // the CPU ignores the mode here and blurs
        double c1 = std::exp(-1.0 / (2.0 * sigma * sigma));
        const double csum = 2.0 * c1 + 1.0;
        c1 /= csum;
        const double c0 = 1.0 / csum;
        Buffer *tmp = run.plane();
        if (!tmp) {
            return false;
        }
        Sep3PC h{unsigned(W), unsigned(H), 0u, float(c0), float(c1)};
        Sep3PC v{unsigned(W), unsigned(H), 1u, float(c0), float(c1)};
        std::vector<Pass::Binding> hb{Pass::Binding(&src, false),
                                      Pass::Binding(tmp, true)};
        std::vector<Pass::Binding> vb{Pass::Binding(tmp, false),
                                      Pass::Binding(&dst, true)};
        Pass *p = run.reserve(2);
        return p && p->dispatch2D("gb_sep3", hb, &h, sizeof(h), W, H) &&
               p->dispatch2D("gb_sep3", vb, &v, sizeof(v), W, H);
    }

    if (mode != BlurMode::STANDARD && !same && sigma <= GAUSS_7X7_LIMIT) {
        const int R = sigma <= GAUSS_5X5_LIMIT ? 2 : 3;
        Buffer *k = run.upload(kernelTable(sigma, R));
        if (!k) {
            return false;
        }
        KxkPC pc{unsigned(W), unsigned(H), unsigned(mode), R};
        std::vector<Pass::Binding> b;
        b.push_back(Pass::Binding(&src, false));
        b.push_back(Pass::Binding(&dst, true));
        b.push_back(Pass::Binding(div ? div : &src, false));
        b.push_back(Pass::Binding(k, false));
        Pass *p = run.reserve(1);
        return p && p->dispatch2D("gb_kxk", b, &pc, sizeof(pc), W, H);
    }

    const bool sse = sigma < GAUSS_DOUBLE;
    if (!sse) {
        mode = BlurMode::STANDARD; // so does the CPU
    }
    IirPC f;
    iirFactors(sigma, sse, f);
    Buffer *T = run.plane();
    Buffer *hor = run.plane();
    return T && hor &&
           iirPass(run, src, *T, *hor, nullptr, W, H, false,
                   BlurMode::STANDARD, f) &&
           iirPass(run, *hor, *T, dst, div, W, H, true, mode, f);
}

}}} // namespace art::engine::gpu
