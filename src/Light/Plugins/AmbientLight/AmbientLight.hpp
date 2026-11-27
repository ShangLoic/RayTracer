/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** AmbientLight
*/

#pragma once
#include "../../ALight.hpp"
#include <memory>

namespace Light {
    class AmbientLight : public ALight{
        public:
            AmbientLight(float intensity = 0, Color color = WHITE);
            ~AmbientLight();

            Color calculateColor(DataHits dataHit, std::unique_ptr<BVHNode> &graph) override;

        protected:
        private:
    };
}
