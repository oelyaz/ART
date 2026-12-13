/*
 * tiffdiff: compare two RGB TIFF files of equal size (8/16-bit integer or
 * 32-bit float) and print per-channel difference statistics.
 *
 * Usage: tiffdiff a.tif b.tif [threshold]
 *
 * Values are normalized to [0, 1] before comparing. The exit status is 0 when
 * the largest difference is at most `threshold` (default 1/255), 1 when it is
 * larger, and 2 on an I/O error.
 */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <tiffio.h>

typedef struct {
    uint32_t w, h;
    uint16_t spp, bps, fmt;
    float *px;
} Image;

static int load(const char *fn, Image *img)
{
    TIFF *tif = TIFFOpen(fn, "r");
    if (!tif) {
        return 0;
    }
    uint16_t planar = PLANARCONFIG_CONTIG;
    img->fmt = SAMPLEFORMAT_UINT;
    TIFFGetField(tif, TIFFTAG_IMAGEWIDTH, &img->w);
    TIFFGetField(tif, TIFFTAG_IMAGELENGTH, &img->h);
    TIFFGetFieldDefaulted(tif, TIFFTAG_SAMPLESPERPIXEL, &img->spp);
    TIFFGetFieldDefaulted(tif, TIFFTAG_BITSPERSAMPLE, &img->bps);
    TIFFGetFieldDefaulted(tif, TIFFTAG_SAMPLEFORMAT, &img->fmt);
    TIFFGetFieldDefaulted(tif, TIFFTAG_PLANARCONFIG, &planar);
    if (planar != PLANARCONFIG_CONTIG || img->spp < 3) {
        fprintf(stderr, "%s: only contiguous RGB is supported\n", fn);
        TIFFClose(tif);
        return 0;
    }
    img->px = malloc(sizeof(float) * 3 * (size_t)img->w * img->h);
    tdata_t line = _TIFFmalloc(TIFFScanlineSize(tif));
    for (uint32_t y = 0; y < img->h; ++y) {
        if (TIFFReadScanline(tif, line, y, 0) < 0) {
            TIFFClose(tif);
            return 0;
        }
        for (uint32_t x = 0; x < img->w; ++x) {
            for (int c = 0; c < 3; ++c) {
                size_t i = (size_t)x * img->spp + c;
                float v;
                if (img->fmt == SAMPLEFORMAT_IEEEFP && img->bps == 32) {
                    v = ((float *)line)[i];
                } else if (img->bps == 16) {
                    v = ((uint16_t *)line)[i] / 65535.f;
                } else {
                    v = ((uint8_t *)line)[i] / 255.f;
                }
                img->px[((size_t)y * img->w + x) * 3 + c] = v;
            }
        }
    }
    _TIFFfree(line);
    TIFFClose(tif);
    return 1;
}

int main(int argc, char **argv)
{
    if (argc < 3) {
        fprintf(stderr, "usage: %s a.tif b.tif [threshold]\n", argv[0]);
        return 2;
    }
    const double thr = argc > 3 ? atof(argv[3]) : 1.0 / 255.0;
    Image a, b;
    if (!load(argv[1], &a) || !load(argv[2], &b)) {
        fprintf(stderr, "cannot read input\n");
        return 2;
    }
    if (a.w != b.w || a.h != b.h) {
        fprintf(stderr, "size mismatch: %ux%u vs %ux%u\n", a.w, a.h, b.w, b.h);
        return 2;
    }
    const size_t n = (size_t)a.w * a.h;
    /* TIFFDIFF_INGAMUT=1: skip pixels with a channel of a outside [0, 1] */
    const int ingamut = getenv("TIFFDIFF_INGAMUT") != NULL;
    size_t skipped = 0;
    double maxd = 0, sum[3] = {0, 0, 0}, sq[3] = {0, 0, 0}, mx[3] = {0, 0, 0};
    size_t over[3] = {0, 0, 0}, nan = 0;
    for (size_t i = 0; i < n; ++i) {
        if (ingamut) {
            int out = 0;
            for (int c = 0; c < 3; ++c) {
                float v = a.px[i * 3 + c];
                out |= !(v >= 0.f && v <= 1.f);
            }
            if (out) {
                ++skipped;
                continue;
            }
        }
        for (int c = 0; c < 3; ++c) {
            float va = a.px[i * 3 + c], vb = b.px[i * 3 + c];
            if (isnan(va) != isnan(vb)) {
                ++nan;
                continue;
            }
            if (isnan(va)) {
                continue;
            }
            double d = fabs((double)va - vb);
            sum[c] += d;
            sq[c] += d * d;
            if (d > mx[c]) {
                mx[c] = d;
            }
            if (d > thr) {
                ++over[c];
            }
        }
    }
    /* TIFFDIFF_SHOW=N: print the first N pixels above the threshold */
    const char *show = getenv("TIFFDIFF_SHOW");
    for (size_t i = 0, k = 0; show && i < n && k < (size_t)atoi(show); ++i) {
        for (int c = 0; c < 3; ++c) {
            if (fabs((double)a.px[i * 3 + c] - b.px[i * 3 + c]) > thr) {
                printf("x=%zu y=%zu  a=(%g %g %g)  b=(%g %g %g)\n", i % a.w,
                       i / a.w, a.px[i * 3], a.px[i * 3 + 1], a.px[i * 3 + 2],
                       b.px[i * 3], b.px[i * 3 + 1], b.px[i * 3 + 2]);
                ++k;
                break;
            }
        }
    }
    const char *names = "RGB";
    for (int c = 0; c < 3; ++c) {
        double mse = sq[c] / n;
        double psnr = mse > 0 ? 10.0 * log10(1.0 / mse) : INFINITY;
        printf("%c: max %.6f  mean %.7f  psnr %.1f dB  >thr %zu (%.4f%%)\n",
               names[c], mx[c], sum[c] / n, psnr, over[c],
               100.0 * over[c] / n);
        if (mx[c] > maxd) {
            maxd = mx[c];
        }
    }
    if (ingamut) {
        printf("skipped out of gamut: %zu (%.2f%%)\n", skipped,
               100.0 * skipped / n);
    }
    if (nan) {
        printf("NaN mismatches: %zu\n", nan);
    }
    return (maxd <= thr && !nan) ? 0 : 1;
}
