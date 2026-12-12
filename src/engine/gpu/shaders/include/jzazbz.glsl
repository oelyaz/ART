/* JzAzBz / JzCzHz conversions of color.cc (PQ, PQ_inv, xyz2jzazbz,
 * jzazbz2xyz with the Bradford D50 <-> D65 adaptation, jzazbz2jzch and back).
 * PQ and its inverse use the closed forms where the CPU interpolates a table
 * inside [0, 1].  ws* and iws* are the rows of the working space's RGB -> XYZ
 * matrix and of its inverse. */
#ifndef ART_JZAZBZ_GLSL
#define ART_JZAZBZ_GLSL

float PQ(float X)
{
    X = max(X, 1e-10);
    float XX = pow(X * 1e-4, 0.1593017578125);
    return pow((0.8359375 + 18.8515625 * XX) / (1.0 + 18.6875 * XX), 134.034375);
}

float PQ_inv(float X)
{
    X = max(X, 1e-10);
    float XX = pow(X, 7.460772656268214e-03);
    return 1e4 * pow((0.8359375 - XX) / (18.6875 * XX - 18.8515625), 6.277394636015326);
}

vec3 rgb2jzczhz(vec3 rgb, vec3 ws0, vec3 ws1, vec3 ws2)
{
    vec3 xyz = vec3(dot(ws0, rgb), dot(ws1, rgb), dot(ws2, rgb));
    // XYZ_D50_to_D65
    vec3 d = vec3(0.9555766 * xyz.x - 0.0230393 * xyz.y + 0.0631636 * xyz.z,
                  -0.0282895 * xyz.x + 1.0099416 * xyz.y + 0.0210077 * xyz.z,
                  0.0122982 * xyz.x - 0.0204830 * xyz.y + 1.3299098 * xyz.z);
    float Lp = PQ(0.674207838 * d.x + 0.382799340 * d.y - 0.047570458 * d.z);
    float Mp = PQ(0.149284160 * d.x + 0.739628340 * d.y + 0.083327300 * d.z);
    float Sp = PQ(0.070941080 * d.x + 0.174768000 * d.y + 0.670970020 * d.z);
    float Iz = 0.5 * (Lp + Mp);
    float az = 3.524000 * Lp - 4.066708 * Mp + 0.542708 * Sp;
    float bz = 0.199076 * Lp + 1.096799 * Mp - 1.295875 * Sp;
    float Jz = (0.44 * Iz) / (1.0 - 0.56 * Iz) - 1.6295499532821566e-11;
    return vec3(Jz, sqrt(bz * bz + az * az), atan(bz, az));
}

vec3 jzczhz2rgb(float Jz, float cz, float hz, vec3 iws0, vec3 iws1, vec3 iws2)
{
    float bz = cz * sin(hz);
    float az = cz * cos(hz);
    Jz = Jz + 1.6295499532821566e-11;
    float Iz = Jz / (0.44 + 0.56 * Jz);
    float L = PQ_inv(Iz + 1.386050432715393e-1 * az + 5.804731615611869e-2 * bz);
    float M = PQ_inv(Iz - 1.386050432715393e-1 * az - 5.804731615611891e-2 * bz);
    float S = PQ_inv(Iz - 9.601924202631895e-2 * az - 8.118918960560390e-1 * bz);
    vec3 xyz = vec3(1.661373055774069 * L - 9.145230923250668e-01 * M + 2.313620767186147e-01 * S,
                    -3.250758740427037e-01 * L + 1.571847038366936 * M - 2.182538318672940e-01 * S,
                    -9.098281098284756e-02 * L - 3.127282905230740e-01 * M + 1.522766561305260 * S);
    // XYZ_D65_to_D50
    vec3 d = vec3(1.0478112 * xyz.x + 0.0228866 * xyz.y - 0.0501270 * xyz.z,
                  0.0295424 * xyz.x + 0.9904844 * xyz.y - 0.0170491 * xyz.z,
                  -0.0092345 * xyz.x + 0.0150436 * xyz.y + 0.7521316 * xyz.z);
    return vec3(dot(iws0, d), dot(iws1, d), dot(iws2, d));
}

#endif
