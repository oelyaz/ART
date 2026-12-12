/* -*- C++ -*-
 *
 *  This file is part of ART.
 *
 *  Copyright (c) 2026 Alberto Griggio <alberto.griggio@gmail.com>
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

// Upload/download of one W x H float plane to/from a device buffer; see doc/gpu_pipeline.md §2.6.
#pragma once

#ifdef ART_USE_VULKAN

#include "vk_context.h"
#include "vk_pass.h"
#include "../pipelineprofile.h"

#include <cstring>
#include <vector>

namespace art { namespace engine {
namespace gpu {

/* Copy H rows of W floats between row pointers and a packed W x H array, on
 * all threads: one thread cannot saturate the memory bus, least of all when
 * the packed side is a write-combined PCIe BAR mapping. */
inline void packRows(float *dst, const float *const *rows, int W, int H)
{
#ifdef _OPENMP
#pragma omp parallel for if (size_t(W) * size_t(H) >= 1u << 18)
#endif
    for (int y = 0; y < H; ++y) {
        std::memcpy(dst + size_t(y) * W, rows[y], size_t(W) * sizeof(float));
    }
}

inline void unpackRows(float *const *rows, const float *src, int W, int H)
{
#ifdef _OPENMP
#pragma omp parallel for if (size_t(W) * size_t(H) >= 1u << 18)
#endif
    for (int y = 0; y < H; ++y) {
        std::memcpy(rows[y], src + size_t(y) * W, size_t(W) * sizeof(float));
    }
}

/* Row pointers -> a packed W x H device buffer.  A mapped destination is
 * written directly; otherwise the rows are packed straight into a staging
 * buffer (no intermediate host copy) and copied on the device.  The staging
 * buffer comes from `staging_pool`, or this thread's staging pool if null. */
inline bool uploadRows(Context &ctx, BufferPool *staging_pool,
                       const float *const *rows, int W, int H, Buffer &dst)
{
    ART_PROFILE_SCOPE("gpu:upload-rows");
    const size_t bytes = size_t(W) * size_t(H) * sizeof(float);
    if (!dst.valid() || dst.size() < bytes) {
        return false;
    }
    if (dst.mapped()) {
        packRows(static_cast<float *>(dst.mapped()), rows, W, H);
        dst.flush(0, bytes);
        return true;
    }
    BufferPool &pool =
        staging_pool ? *staging_pool : ctx.stagingPoolForThisThread();
    PoolScope scope(pool);
    Buffer *st = pool.get(bytes);
    if (!st || !st->mapped()) {
        return false;
    }
    packRows(static_cast<float *>(st->mapped()), rows, W, H);
    st->flush(0, bytes);
    return copyBufferToBuffer(ctx, *st, 0, dst, 0, bytes);
}

/* A packed W x H device buffer -> row pointers.  Reads the mapping directly
 * only on unified memory: on a discrete GPU a mapped buffer is the uncached
 * PCIe BAR window, so the data goes through cached staging memory instead. */
inline bool downloadRows(Context &ctx, BufferPool *staging_pool, Buffer &src,
                         float *const *rows, int W, int H)
{
    ART_PROFILE_SCOPE("gpu:download-rows");
    const size_t bytes = size_t(W) * size_t(H) * sizeof(float);
    if (!src.valid() || src.size() < bytes) {
        return false;
    }
    if (src.mapped() && ctx.caps().unified_memory) {
        src.invalidate(0, bytes);
        unpackRows(rows, static_cast<const float *>(src.mapped()), W, H);
        return true;
    }
    BufferPool &pool =
        staging_pool ? *staging_pool : ctx.stagingPoolForThisThread();
    PoolScope scope(pool);
    Buffer *st = pool.get(bytes);
    if (!st || !st->mapped() ||
        !copyBufferToBuffer(ctx, src, 0, *st, 0, bytes)) {
        return false;
    }
    st->invalidate(0, bytes);
    unpackRows(rows, static_cast<const float *>(st->mapped()), W, H);
    return true;
}

/* Copies into an already-allocated buffer -- use this, not uploadPlane()
 * below, when `out` came from a pool (uploadPlane() replaces it with a
 * fresh buffer, silently defeating the pool). */
inline bool uploadPlaneInto(Context &ctx, float **src, int W, int H, Buffer &out,
                            BufferPool *staging_pool = nullptr)
{
    return uploadRows(ctx, staging_pool, src, W, H, out);
}

inline bool uploadPlane(Context &ctx, float **src, int W, int H, Buffer &out,
                        BufferPool *staging_pool = nullptr)
{
    const size_t bytes = (size_t)W * H * sizeof(float);
    out = ctx.createBuffer(bytes, HostMemoryMode::PREFER_DEVICE_LOCAL);
    if (!out.valid()) {
        return false;
    }
    return uploadPlaneInto(ctx, src, W, H, out, staging_pool);
}

inline bool downloadPlane(Context &ctx, Buffer &buf, int W, int H, float **dst,
                          BufferPool *staging_pool = nullptr)
{
    return downloadRows(ctx, staging_pool, buf, dst, W, H);
}


} // namespace gpu
}} // namespace art::engine

#endif // ART_USE_VULKAN
