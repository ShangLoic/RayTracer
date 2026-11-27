/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** AMath
*/

#include "AMath.hpp"

Math::AMath::~AMath()
{
}

double Math::AMath::getX() const {
    return _x;
}

void Math::AMath::setX(double value) {
    _x = value;
}

double Math::AMath::getY() const {
    return _y;
}

void Math::AMath::setY(double value) {
    _y = value;
}

double Math::AMath::getZ() const {
    return _z;
}

void Math::AMath::setZ(double value) {
    _z = value;
}

double Math::AMath::degToRad(double value) {
    return value * (PI / 180);
}