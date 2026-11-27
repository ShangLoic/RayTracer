/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Enums
*/

#pragma once

namespace Utils {
    enum ErrorType {
        DIV_ZERO,
        INVALID_ARGUMENTS,
        UNKNOWN,
    };
}

namespace Math {
    enum Axis {
        X,
        Y,
        Z,
    };
}

namespace Primitive {
    enum TypePrimitive {
        SPHERE,
        PLANE,
        CYLINDER,
        CONE,
    };
}

namespace Light {
    enum TypeLight {
        POINT_LIGHT,
        AMBIANT_LIGHT,
        DIRECTIONAL_LIGHT,
    };
}

enum Mode {
    SFML,
    PPM,
};

enum ASA {
    ON,
    OFF,
};