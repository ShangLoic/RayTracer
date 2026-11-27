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

// std::unique_ptr<Light::ILight> Light::LightBuilder::build(std::string str) {
//     Factory _factory;
//     std::unique_ptr<Light::ILight> light = _factory.createLight(str);

//     light->setColor(_color)
//     .setIntensity(_intensity)
//     .setVector(_vector)
//     .setOrigin(_origin);

//     reset();
//     return light;
// }


std::unique_ptr<Light::ILight> Light::LightBuilder::build(std::string str) {
    // std::cerr << "[DEBUG][LightBuilder] build() entered, type = "
            //   << str << std::endl;

    Factory _factory;

    // std::cerr << "[DEBUG][LightBuilder] Factory constructed" << std::endl;

    std::unique_ptr<Light::ILight> light = _factory.createLight(str);

    // std::cerr << "[DEBUG][LightBuilder] createLight returned: "
            //   << light.get() << std::endl;

    if (!light) {
        // std::cerr << "[ERROR][LightBuilder] createLight returned nullptr"
                //   << std::endl;
        throw std::runtime_error("Failed to create light: " + str);
    }

    // std::cerr << "[DEBUG][LightBuilder] Before setColor" << std::endl;
    light->setColor(_color);

    // std::cerr << "[DEBUG][LightBuilder] Before setIntensity" << std::endl;
    light->setIntensity(_intensity);

    // std::cerr << "[DEBUG][LightBuilder] Before setVector" << std::endl;
    light->setVector(_vector);

    // std::cerr << "[DEBUG][LightBuilder] Before setOrigin" << std::endl;
    light->setOrigin(_origin);

    // std::cerr << "[DEBUG][LightBuilder] All setters completed" << std::endl;

    reset();

    // std::cerr << "[DEBUG][LightBuilder] reset completed" << std::endl;
    // std::cerr << "[DEBUG][LightBuilder] Returning light" << std::endl;

    return light;
}
