//
// Created by Ozgur Cimen on 9.03.2026.
//

#pragma once
#include "Vec2.h"
#include "Mat3.h"

typedef struct
{
    Vec2 position;
    Vec2 scale;
    float rotation;
} Transform;

static inline Transform transform_create()
{
    Transform t;
    t.position = vec2(0,0);
    t.scale = vec2(1,1);
    t.rotation = 0;
    return t;
}

static inline Mat3 transform_matrix(Transform* t)
{
    Mat3 T = mat3_translation(t->position);
    Mat3 R = mat3_rotation(t->rotation);
    Mat3 S = mat3_scale(t->scale);

    return mat3_mul(mat3_mul(T,R),S);
}