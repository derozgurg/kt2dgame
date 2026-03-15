//
// Created by Ozgur Cimen on 9.03.2026.
//

#pragma once
#include <math.h>

typedef struct
{
    float x;
    float y;
} Vec2;

static inline Vec2 vec2(float x, float y)
{
    Vec2 v;
    v.x = x;
    v.y = y;
    return v;
}

static inline Vec2 vec2_add(Vec2 a, Vec2 b)
{
    Vec2 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    return r;
}

static inline Vec2 vec2_sub(Vec2 a, Vec2 b)
{
    Vec2 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    return r;
}

static inline Vec2 vec2_mul(Vec2 v, float s)
{
    Vec2 r;
    r.x = v.x * s;
    r.y = v.y * s;
    return r;
}

static inline Vec2 vec2_div(Vec2 v, float s)
{
    Vec2 r;
    r.x = v.x / s;
    r.y = v.y / s;
    return r;
}

static inline float vec2_dot(Vec2 a, Vec2 b)
{
    return a.x * b.x + a.y * b.y;
}

static inline float vec2_length(Vec2 v)
{
    return sqrtf(v.x * v.x + v.y * v.y);
}

static inline Vec2 vec2_normalize(Vec2 v)
{
    float l = vec2_length(v);
    if(l == 0) return vec2(0,0);
    return vec2(v.x/l, v.y/l);
}