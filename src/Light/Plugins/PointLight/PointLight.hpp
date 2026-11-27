/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** PointLight
*/

#pragma once
#include "../../ALight.hpp"
#include <memory>

namespace Light {
    class PointLight : public ALight{
        public:
            PointLight(float intensity = 0, Color color = WHITE, Math::Point3D origin = ORIGIN_POSITION);
            ~PointLight();

            Color calculateColor(DataHits dataHit, std::unique_ptr<BVHNode> &graph) override;

        protected:
        private:
    };
}
