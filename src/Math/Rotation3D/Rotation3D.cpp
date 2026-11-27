/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rotation3D
*/

#include "Rotation3D.hpp"

Math::Rotation3D::Rotation3D(double x, double y, double z) {
    setX(x);
    setY(y);
    setZ(z);
}

Math::Rotation3D::~Rotation3D() {}

void Math::Rotation3D::setX(double value) {
    AMath::setX(std::fmod(value, 360));
}

void Math::Rotation3D::setY(double value) {
    AMath::setY(std::fmod(value, 360));
}

void Math::Rotation3D::setZ(double value) {
    AMath::setZ(std::fmod(value, 360));
}
