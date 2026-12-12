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

/*
 * Stage tools that run end to end on the device and leave the image there for
 * the next tool; see doc/gpu_pipeline.md §3c.
 */
#pragma once

#ifdef ART_USE_VULKAN

#include "vk_pass.h"
#include "../imagefloat.h"

#include <memory>
#include <vector>

namespace art { namespace engine { namespace gpu {

/* Geometry of an Imagefloat's residency buffer, in floats.  Plane p (0 = r,
 * 1 = g, 2 = b) starts at p * plane; row y of a plane at y * stride. */
struct ImageLayout {
    unsigned int w;
    unsigned int h;
    unsigned int stride;
    unsigned int plane;
};

ImageLayout imageLayout(const Imagefloat *img);

/* The working-space luminance row (ws[1][*]) of `img`'s colour space, as the
 * CPU's Color::rgbLuminance and rgb2yuv/yuv2rgb use it. */
void luminanceRow(const Imagefloat *img, float out[3]);

/* One stage tool's run on the device.
 *
 * The constructor makes the image's pixels available on the device without
 * giving up the CPU copy (ImageResidency::forRead), so a failure anywhere
 * before commit() returns has nothing to undo: the tool just runs its CPU
 * code.  commit() submits, and on success marks the image GPU_ONLY in `mode`.
 *
 * A tool must write the residency buffer only in dispatches it records after
 * its last call to reserve() that may submit -- in practice, as the last
 * dispatches before commit().  Everything earlier works in scratch buffers,
 * so a PassSeq boundary inside the tool never exposes a half-written image. */
class StageRun: public NonCopyable {
public:
    StageRun(Imagefloat *img, Context *ctx, BufferPool *pool,
             const char *name);
    ~StageRun();

    bool ok() const { return ok_; }

    Context &context() { return *ctx_; }
    BufferPool &pool() { return *pool_; }
    Buffer &image() { return *img_buf_; }
    const ImageLayout &layout() const { return layout_; }
    int width() const { return int(layout_.w); }
    /* The working-space luminance row, see luminanceRow(). */
    const float *lumaRow() const { return ws_; }
    const Glib::ustring colorSpace() const { return img_->colorSpace(); }
    int height() const { return int(layout_.h); }

    /* A scratch W x H float plane from the pool, or null. */
    Buffer *plane();
    /* A scratch buffer of `floats` floats, or null. */
    Buffer *scratch(size_t floats);
    /* A buffer holding `data`, recorded into the current Pass when small
     * enough, otherwise staged right away; null on failure. */
    Buffer *upload(const float *data, size_t n);
    Buffer *upload(const std::vector<float> &v)
    {
        return upload(v.data(), v.size());
    }

    Pass *reserve(unsigned int n) { return seq_ ? seq_->reserve(n) : nullptr; }

    /* Submit everything recorded so far without committing, so the host can
     * read back an intermediate result (statistics, histograms). */
    bool flush() { return seq_ && seq_->flush(); }

    /* Read back `n` floats from a scratch buffer.  Call flush() first. */
    bool download(Buffer &b, float *out, size_t n);

    bool commit(Imagefloat::Mode mode);

private:
    Imagefloat *img_;
    Context *ctx_;
    BufferPool *pool_;
    const char *name_;
    Buffer *img_buf_;
    ImageLayout layout_;
    float ws_[3];
    std::unique_ptr<PassSeq> seq_;   // null unless ok()
    size_t mark_;
    bool ok_;
    bool committed_;
};

/* The `mode` push constant of the stage kernels: 0 = RGB, 1 = YUV, 2 = LAB,
 * -1 = unsupported (XYZ).  Most kernels take only RGB and YUV; see
 * rgbOrYuv(). */
int modeCode(Imagefloat::Mode mode);

inline bool rgbOrYuv(Imagefloat::Mode mode)
{
    return mode == Imagefloat::Mode::RGB || mode == Imagefloat::Mode::YUV;
}

/* Write the luminance of the resident image (in `mode`, RGB or YUV; false
 * otherwise) to the packed W x H buffer Y, multiplied by `scale`. */
bool extractLuminance(Pass &pass, StageRun &run, Imagefloat::Mode mode,
                      Buffer &Y, float scale);

/* Replace the luminance of the resident image with Y / scale, keeping U and
 * V; the image ends up in YUV mode, exactly as Imagefloat::setMode(YUV)
 * followed by writing the g plane would leave it.  `blend` (may be null) is
 * a W x H mask: Y' = blend * Ynew + (1 - blend) * Yold. */
bool replaceLuminance(Pass &pass, StageRun &run, Imagefloat::Mode mode,
                      Buffer &Y, float scale, Buffer *blend);

/* Minimum and maximum of a packed W x H plane, NaN ignored, into the two
 * uints of `out` in the encoding of shaders/include/st_ordered.glsl.  Kernels
 * read the result on the device; decodeOrdered() turns it into floats on the
 * host. */
bool minMax(StageRun &run, Buffer &src, int W, int H, Buffer &out);
float decodeOrdered(unsigned int v);

/* dst = clamp(src, lo, hi); dst may be src. */
bool clampPlane(StageRun &run, Buffer &src, Buffer &dst, int W, int H,
                float lo, float hi);

/* In-place separable convolution of a packed W x H plane with the symmetric
 * kernel `weights` (2 r + 1 taps), borders clamped; tmp is W x H scratch.
 * An empty kernel is the identity. */
bool convolveSeparable(StageRun &run, Buffer &a, Buffer &tmp, int W, int H,
                       const std::vector<float> &weights);

/* One separable factor of build_gaussian_kernel(sigma) (rt_algo.cc), which
 * Convolution applies with clamped borders. */
std::vector<float> gaussianKernelWeights(float sigma);

enum class BlurMode { STANDARD = 0, DIV = 1, MULT = 2 };

/* gaussianBlur(src, dst, W, H, sigma, nullptr, mode, div) of gauss.cc over
 * packed planes: the same method for the same sigma, with the same borders,
 * including the CPU's choice of a different kernel when src == dst.
 * DIV: dst = div / blur(src); MULT: dst *= blur(src). */
bool gaussianBlur(StageRun &run, Buffer &src, Buffer &dst, int W, int H,
                  double sigma, BlurMode mode = BlurMode::STANDARD,
                  Buffer *div = nullptr);

/* The guided filter (guidedFilter() in guidedfilter.cc) over packed W x H
 * planes; dst may alias src or guide. */
bool guidedFilter(StageRun &run, Buffer &guide, Buffer &src, Buffer &dst,
                  int W, int H, int r, float epsilon);

}}} // namespace art::engine::gpu

#endif // ART_USE_VULKAN
