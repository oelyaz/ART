/* Reading a resident-image pixel in any of the modes the stage tools accept,
 * as RGB.  mode: 0 = RGB, 1 = YUV (g = Y, b = Y - B, r = R - Y), 2 = LAB
 * (g = L, r = a, b = b).  ws* are the rows of the working space's RGB->XYZ
 * matrix, iws* those of its inverse. */
#ifndef ART_ST_PIXEL_GLSL
#define ART_ST_PIXEL_GLSL

#include "art_color.glsl"

vec3 st_yuv2rgb(vec3 p, vec3 ws1)
{
    float Y = p.y, u = p.z, v = p.x;
    float b = Y - u;
    float r = v + Y;
    float g = (Y - r * ws1.x - b * ws1.z) / ws1.y;
    return vec3(r, g, b);
}

vec3 st_lab_of_rgb(vec3 rgb, vec3 ws0, vec3 ws1, vec3 ws2)
{
    vec3 xyz = vec3(dot(ws0, rgb), dot(ws1, rgb), dot(ws2, rgb));
    xyz.x /= 0.9642;   // Color::D50x
    xyz.z /= 0.8249;   // Color::D50z
    float L, a, b;
    art_xyz2lab(xyz, L, a, b);
    return vec3(L, a, b);
}

/* p is (r, g, b) plane values; returns (L, a, b). */
vec3 st_lab_of_pixel(vec3 p, int mode, vec3 ws0, vec3 ws1, vec3 ws2)
{
    if (mode == 2) {
        return vec3(p.y, p.x, p.z);
    }
    vec3 rgb = mode == 1 ? st_yuv2rgb(p, ws1) : p;
    return st_lab_of_rgb(rgb, ws0, ws1, ws2);
}

#endif
