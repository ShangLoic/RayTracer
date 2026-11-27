/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** LightBuilder
*/

#include "LightBuilder.hpp"

Light::LightBuilder &Light::LightBuilder::setIntensity(float intensity) {
    _intensity = intensity;
    return *this;
}

Light::LightBuilder &Light::LightBuilder::setColor(Color color) {
    _color = color;
    return *this;
}

Light::LightBuilder &Light::LightBuilder::setOrigin(Math::Point3D origin) {
    _origin = origin;
    return *this;
}

Light::LightBuilder &Light::LightBuilder::setVector(Math::Vector3D vector) {
    _vector = vector;
    return *this;
}

Light::LightBuilder &Light::LightBuilder::reset() {
    _intensity = 0;
    _color = {};
    _origin = {};
    _vector = {};

    return *this;
}

std::unique_ptr<Light::ILight> Light::LightBuilder::build(std::string str) {
    Factory _factory;
    std::unique_ptr<Light::ILight> light = _factory.createLight(str);

    light->setColor(_color)
    .setIntensity(_intensity)
    .setVector(_vector)
    .setOrigin(_origin);

    reset();
    return light;
}
