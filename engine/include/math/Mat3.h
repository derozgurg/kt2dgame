#pragma once
#include "Vec2.h"
#include <math.h>

typedef struct
{
    float m[9];
} Mat3;

static inline Mat3 mat3_identity()
{
    Mat3 r =
    {{
        1,0,0,
        0,1,0,
        0,0,1
    }};
    return r;
}

static inline Mat3 mat3_translation(Vec2 v)
{
    Mat3 r =
    {{
        1,0,v.x,
        0,1,v.y,
        0,0,1
    }};
    return r;
}

static inline Mat3 mat3_scale(Vec2 v)
{
    Mat3 r =
    {{
        v.x,0,0,
        0,v.y,0,
        0,0,1
    }};
    return r;
}

static inline Mat3 mat3_rotation(float r)
{
    float c = cosf(r);
    float s = sinf(r);

    Mat3 m =
    {{
        c,-s,0,
        s,c,0,
        0,0,1
    }};
    return m;
}

static inline Mat3 mat3_mul(Mat3 a, Mat3 b)
{
    Mat3 r;

    for(int row=0; row<3; row++)
        for(int col=0; col<3; col++)
        {
            r.m[row*3+col] =
                a.m[row*3+0] * b.m[0*3+col] +
                a.m[row*3+1] * b.m[1*3+col] +
                a.m[row*3+2] * b.m[2*3+col];
        }

    return r;
}

static inline Vec2 mat3_transform_point(Mat3 m, Vec2 v)
{
    Vec2 r;

    r.x = m.m[0]*v.x + m.m[1]*v.y + m.m[2];
    r.y = m.m[3]*v.x + m.m[4]*v.y + m.m[5];

    return r;
}