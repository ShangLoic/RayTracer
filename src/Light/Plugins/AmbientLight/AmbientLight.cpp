/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** AmbientLight
*/

#include "AmbientLight.hpp"
#include "Utils/Platform/Platform.hpp"

Light::AmbientLight::AmbientLight(float intensity, Color color) {
    setIntensity(intensity);
    setColor(color);
}

Light::AmbientLight::~AmbientLight() {}



Color Light::AmbientLight::calculateColor(DataHits dataHit, std::unique_ptr<BVHNode> &graph)
{
    double intensity = getIntensity();
    Color clight = getColor().normalize();
    Color pixel(
        clight.getRed() * intensity,
        clight.getGreen() * intensity,
        clight.getBlue() * intensity
    );
    return pixel;
}

extern "C"
{
    RAYTRACER_PLUGIN_EXPORT
    std::unique_ptr<Light::ILight> create_AmbientLight()
    {
        return std::make_unique<Light::AmbientLight>();
    }
}
