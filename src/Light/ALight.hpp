/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** ALight
*/

#pragma once
#include "ILight.hpp"

namespace Light {
    class ALight : public ILight{
        public:
            ALight() = default;

            float getIntensity() const override;
            Color getColor() const override;
            Math::Point3D getOrigin() const override;
            Math::Vector3D getVector() const override;

            ILight &setIntensity(float intensity) override;
            ILight &setColor(Color color) override;
            ILight &setOrigin(Math::Point3D origin) override;
            ILight &setVector(Math::Vector3D vector) override;
            Color calculateColor(DataHits dataHit, std::unique_ptr<BVHNode> &graph) override;
        protected:
        private:
            Math::Point3D _origin;
            Math::Vector3D _vector;
            float _intensity;
            Color _color;
    };
}
