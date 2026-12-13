/* -*- C++ -*-
 *
 *  This file is part of ART.
 *
 *  Copyright (c) 2019-2026 Alberto Griggio <alberto.griggio@gmail.com>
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

#include "../utils/multilangmgr.h"
#include "clutstore.h"
#include "color.h"
#include "curves.h"
#include "improcfun.h"
#include "gpu/stage.h"

#ifdef _OPENMP
#include <omp.h>
#endif

namespace art { namespace engine {

namespace {

#ifdef ART_USE_VULKAN

struct FilmSimPC {
    unsigned int w, h, stride, plane;
    int mode;
    unsigned int level;
    float flm1, flm2, strength;
    unsigned int same_profile;
    float ws10, ws11, ws12;
};

std::vector<float> lut_samples(const LUTf &lut)
{
    std::vector<float> ret(65536);
    for (int i = 0; i < 65536; ++i) {
        ret[i] = lut[i];
    }
    return ret;
}

/* CLUTApplication::operator() for a HaldCLUT, on the device. */
bool film_simulation_gpu(Imagefloat *img, const CLUTApplication &clut,
                         gpu::Context *ctx, gpu::BufferPool *pool)
{
    CLUTApplication::HaldInfo hi;
    if (!clut.haldInfo(hi)) {
        return false;
    }
    gpu::StageRun run(img, ctx, pool, "filmSimulation");
    if (!run.ok() || !gpu::rgbOrYuv(img->mode())) {
        return false;
    }
    const int W = run.width();
    const int H = run.height();
    const gpu::ImageLayout &l = run.layout();
    const unsigned int level = hi.clut->level();

    std::vector<float> prm(36);
    const TMatrix *m[4] = {&hi.work2xyz, &hi.xyz2clut, &hi.clut2xyz,
                           &hi.xyz2work};
    for (int k = 0; k < 4; ++k) {
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                prm[9 * k + 3 * i + j] = (*m[k])[i][j];
            }
        }
    }
    static const std::vector<float> gam = lut_samples(Color::gamma2curve);
    static const std::vector<float> igam = lut_samples(Color::igammatab_srgb);
    // two uint16 per float slot: the kernel reads the bits as uints
    const size_t entries = size_t(level) * level * level;
    gpu::Buffer *cb = run.upload(
        reinterpret_cast<const float *>(hi.clut->data()), entries * 2);
    gpu::Buffer *pb = run.upload(prm);
    gpu::Buffer *gb = run.upload(gam);
    gpu::Buffer *ib = run.upload(igam);
    gpu::Pass *p = run.reserve(1);
    if (!cb || !pb || !gb || !ib || !p) {
        return false;
    }
    FilmSimPC pc{l.w, l.h, l.stride, l.plane, gpu::modeCode(img->mode()),
                 level, hi.clut->levelMinusOne(), hi.clut->levelMinusTwo(),
                 hi.strength, hi.same_profile ? 1u : 0u, run.lumaRow()[0],
                 run.lumaRow()[1], run.lumaRow()[2]};
    std::vector<gpu::Pass::Binding> b{
        gpu::Pass::Binding(&run.image(), true), gpu::Pass::Binding(pb, false),
        gpu::Pass::Binding(cb, false), gpu::Pass::Binding(gb, false),
        gpu::Pass::Binding(ib, false)};
    return p->dispatch2D("film_sim", b, &pc, sizeof(pc), W, H) &&
           run.commit(Imagefloat::Mode::RGB);
}

#endif // ART_USE_VULKAN

} // namespace

// pipette for the curves of a CTL script: the buffer is filled with the
// position in the curve of each pixel, as computed by ART_fill_pipette. If
// clut is null (tool disabled, or script not usable), the buffer is zeroed.
void ImProcFunctions::fillCTLPipette(CLUTApplication *clut, Imagefloat *img,
                                     const CTLGuideSet *guides)
{
    const art::utils::EditUniqueID eid =
        pipetteBuffer ? pipetteBuffer->getEditID() : art::utils::EUID_None;
    if (!art::utils::isCTLEditID(eid) ||
        (art::utils::ctlEditValue(eid) & art::utils::EUID_CTL_COLORCORRECTION_TAG) ||
        pipetteBuffer->getDataProvider()
                ->getCurrSubscriber()
                ->getPipetteBufferType() != art::utils::BT_IMAGEFLOAT) {
        return;
    }
    Imagefloat *buf = pipetteBuffer->getImgFloatBuffer();
    if (!buf) {
        return;
    }

    const int W = buf->getWidth();
    const int H = buf->getHeight();
    const int curve_id = art::utils::ctlEditCurve(eid);
    const bool ok = clut && img && clut->hasPipette() &&
                    art::utils::ctlEditBase(eid) == art::utils::ctlEditBase(false);

#ifdef _OPENMP
#pragma omp parallel for if (multiThread)
#endif
    for (int y = 0; y < H; ++y) {
        float *r = buf->r(y);
        float *g = buf->g(y);
        float *b = buf->b(y);
        if (ok) {
            memcpy(r, img->r(y), sizeof(float) * W);
            memcpy(g, img->g(y), sizeof(float) * W);
            memcpy(b, img->b(y), sizeof(float) * W);
#ifdef _OPENMP
            int thread_id = omp_get_thread_num();
#else
            int thread_id = 0;
#endif
            const float *rows[CTL_MAX_GUIDES] = {nullptr, nullptr, nullptr};
            if (guides) {
                guides->rows(y, rows);
            }
            if (clut->fillPipette(thread_id, curve_id, W, r, g, b,
                                  guides ? rows : nullptr)) {
                continue;
            }
        }
        // no pipette for this curve, or an error: no marker
        for (int x = 0; x < W; ++x) {
            r[x] = g[x] = b[x] = 0.f;
        }
    }
}

void ImProcFunctions::filmSimulation(Imagefloat *img)
{
    if (!params->filmSimulation.enabled) {
        fillCTLPipette(nullptr, nullptr);
        return;
    }

#ifdef _OPENMP
    int num_threads = multiThread ? omp_get_max_threads() : 1;
#else
    int num_threads = 1;
#endif
    CLUTApplication clut(
        params->filmSimulation.clutFilename, params->icm.workingProfile,
        float(params->filmSimulation.strength) / 100.f, num_threads, true);

    if (clut) {
        CLUTApplication::Quality q = CLUTApplication::Quality::HIGHEST;
        switch (cur_pipeline) {
        case Pipeline::THUMBNAIL:
            q = CLUTApplication::Quality::LOW;
            break;
        case Pipeline::NAVIGATOR:
            q = CLUTApplication::Quality::MEDIUM;
            break;
        case Pipeline::PREVIEW:
            if (scale > 1) {
                q = CLUTApplication::Quality::HIGH;
            }
            break;
        default:
            break;
        }
        if (clut.set_param_values(params->filmSimulation.lut_params, q)) {
#ifdef ART_USE_VULKAN
            // a HaldCLUT has no pipette: fillCTLPipette() only zeroes it
            if (film_simulation_gpu(img, clut, getGPUContext(),
                                    getGPUPool())) {
                fillCTLPipette(nullptr, nullptr);
                return;
            }
#endif
            img->syncCpuForWrite();
            img->setMode(Imagefloat::Mode::RGB, multiThread);
            // the guides, if the script needs any, are computed from the input
            // of the tool
            CTLGuideSet guides;
            const bool has_guide = clut.wantsGuide();
#ifdef ART_USE_CTL
            if (has_guide) {
                compute_ctl_guides(img, clut.guidesMask(),
                                   params->icm.workingProfile, scale,
                                   multiThread, guides);
            }
#endif
            fillCTLPipette(&clut, img, has_guide ? &guides : nullptr);
            clut(img, has_guide ? &guides : nullptr);
        } else {
            fillCTLPipette(nullptr, nullptr);
            if (plistener) {
                plistener->error(Glib::ustring::compose(
                    art::utils::M("TP_FILMSIMULATION_LABEL") + " - " +
                        art::utils::M("ERROR_MSG_INVALID_LUT_PARAMS"),
                    params->filmSimulation.clutFilename));
            }
        }
    } else {
        fillCTLPipette(nullptr, nullptr);
        if (plistener) {
            plistener->error(Glib::ustring::compose(
                art::utils::M("TP_FILMSIMULATION_LABEL") + " - " +
                    art::utils::M("ERROR_MSG_FILE_READ"),
                params->filmSimulation.clutFilename.empty()
                    ? "(" + art::utils::M("GENERAL_NONE") + ")"
                    : params->filmSimulation.clutFilename));
        }
    }
}

}} // namespace art::engine
