/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Ray
*/

#include "Ray.hpp"

RayTracer::Ray::Ray(Math::Point3D point3D, Math::Vector3D vector3D) {
    _origin = point3D;
    _vector = vector3D;
}

RayTracer::Ray::~Ray() {}

void RayTracer::Ray::setOrigin(Math::Point3D origin) {
    _origin = origin;
}

Math::Point3D RayTracer::Ray::getOrigin() const {
    return _origin;
}

void RayTracer::Ray::setVector(Math::Vector3D vector) {
    _vector = vector;
}

Math::Vector3D RayTracer::Ray::getVector() const {
    return _vector;
}
