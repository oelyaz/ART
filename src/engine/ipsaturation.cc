/* -*- C++ -*-
 *
 *  This file is part of ART.
 *
 *  Copyright (c) 2019 Alberto Griggio <alberto.griggio@gmail.com>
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

#include "color.h"
#include "curves.h"
#include "improcfun.h"
#include "rt_math.h"
#include "gpu/stage.h"

namespace art { namespace engine {

namespace {

#ifdef ART_USE_VULKAN

struct SaturationPC {
    unsigned int w, h, stride, plane;
    int mode;
    float saturation;
    float vibrance;
    int vib;
    float ws0, ws1, ws2;
};

bool saturation_vibrance_gpu(Imagefloat *rgb, float saturation,
                             float vibrance, bool vib, gpu::Context *ctx,
                             gpu::BufferPool *pool)
{
    gpu::StageRun run(rgb, ctx, pool, "saturationVibrance");
    if (!run.ok() || !gpu::rgbOrYuv(rgb->mode())) {
        return false;
    }
    const gpu::ImageLayout &l = run.layout();
    SaturationPC pc{l.w, l.h, l.stride, l.plane, gpu::modeCode(rgb->mode()),
                    saturation, vibrance, vib ? 1 : 0, run.lumaRow()[0],
                    run.lumaRow()[1], run.lumaRow()[2]};
    std::vector<gpu::Pass::Binding> b{gpu::Pass::Binding(&run.image(), true)};
    gpu::Pass *p = run.reserve(1);
    return p &&
           p->dispatch2D("st_saturation", b, &pc, sizeof(pc), l.w, l.h) &&
           run.commit(Imagefloat::Mode::RGB);
}

#endif // ART_USE_VULKAN

float apply_vibrance(float x, float vib)
{
    static const float noise = pow_F(2.f, -16.f);
    float ax = std::abs(x / 65535.f);
    if (ax > noise) {
        return SGN(x) * pow_F(ax, vib) * 65535.f;
    } else {
        return x;
    }
}

} // namespace

void ImProcFunctions::saturationVibrance(Imagefloat *rgb)
{
    if (params->saturation.enabled &&
        (params->saturation.saturation || params->saturation.vibrance)) {
        const float saturation = 1.f + params->saturation.saturation / 100.f;
        const float vibrance = 1.f - params->saturation.vibrance / 1000.f;
#ifdef ART_USE_VULKAN
        if (saturation_vibrance_gpu(rgb, saturation, vibrance,
                                    params->saturation.vibrance,
                                    getGPUContext(), getGPUPool())) {
            return;
        }
#endif
        rgb->syncCpuForWrite();
        rgb->setMode(Imagefloat::Mode::RGB, multiThread);
        const int W = rgb->getWidth();
        const int H = rgb->getHeight();
        TMatrix ws = ICCStore::getInstance()->workingSpaceMatrix(
            params->icm.workingProfile);
        const float noise = pow_F(2.f, -16.f);
        const bool vib = params->saturation.vibrance;

#ifdef _OPENMP
#pragma omp parallel for if (multiThread)
#endif
        for (int i = 0; i < H; ++i) {
            for (int j = 0; j < W; ++j) {
                float &r = rgb->r(i, j);
                float &g = rgb->g(i, j);
                float &b = rgb->b(i, j);
                float l = Color::rgbLuminance(r, g, b, ws);
                float rl = r - l;
                float gl = g - l;
                float bl = b - l;
                if (vib) {
                    rl = apply_vibrance(rl, vibrance);
                    gl = apply_vibrance(gl, vibrance);
                    bl = apply_vibrance(bl, vibrance);
                    assert(rl == rl);
                    assert(gl == gl);
                    assert(bl == bl);
                }
                r = max(l + saturation * rl, noise);
                g = max(l + saturation * gl, noise);
                b = max(l + saturation * bl, noise);
            }
        }
    }
}

}} // namespace art::engine
