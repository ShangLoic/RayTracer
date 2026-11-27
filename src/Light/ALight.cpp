/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** ALight
*/

#include "ALight.hpp"

float Light::ALight::getIntensity() const {
    return _intensity;
}

Color Light::ALight::getColor() const {
    return _color;
}

Math::Point3D Light::ALight::getOrigin() const {
    return _origin;
}

Math::Vector3D Light::ALight::getVector() const {
    return _vector;
}

Light::ILight &Light::ALight::setIntensity(float intensity) {
    _intensity = intensity;
    return *this;
}

Light::ILight &Light::ALight::setColor(Color color) {
    _color = color;
    return *this;
}

Light::ILight &Light::ALight::setOrigin(Math::Point3D origin) {
    _origin = origin;
    return *this;
}

Light::ILight &Light::ALight::setVector(Math::Vector3D vector) {
    _vector = vector;
    return *this;
}

Color Light::ALight::calculateColor(DataHits dataHit, std::unique_ptr<BVHNode> &graph) 
{
    return BLACK;
}
