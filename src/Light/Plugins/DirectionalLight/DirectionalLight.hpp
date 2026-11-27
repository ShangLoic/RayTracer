/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** DirectionalLight
*/

#pragma once
#include "../../ALight.hpp"
#include <memory>

namespace Light {
    class DirectionalLight : public ALight {
        public:
            DirectionalLight(float intensity = 0, Color color = WHITE, Math::Vector3D vector = ORIGIN_VECTOR);
            ~DirectionalLight();

            Color calculateColor(DataHits dataHit, std::unique_ptr<BVHNode> &graph) override;

        protected:
        private:
    };
}
