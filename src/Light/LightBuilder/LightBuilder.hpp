/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** LightBuilder
*/

#ifndef LIGHTBUILDER_HPP_
#define LIGHTBUILDER_HPP_
#include "../ALight.hpp"
#include <memory>
#include "../../Utils/Factory/Factory.hpp"

namespace Light {
    class LightBuilder {
        public:
            LightBuilder() = default;
            ~LightBuilder() = default;

            LightBuilder &setIntensity(float intensity);
            LightBuilder &setColor(Color color);
            LightBuilder &setOrigin(Math::Point3D origin);
            LightBuilder &setVector(Math::Vector3D vector);
            LightBuilder &reset();

            std::unique_ptr<Light::ILight> build(std::string str);

        protected:
        private:
            Math::Point3D _origin;
            Math::Vector3D _vector;
            float _intensity;
            Color _color;
    };
}

#endif /* !LIGHTBUILDER_HPP_ */
