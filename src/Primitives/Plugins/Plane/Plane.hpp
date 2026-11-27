/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Plane
*/

#pragma once
#include "../../APrimitive.hpp"
#include <memory>
#include "../../../Utils/Enums.hpp"

namespace Primitive {
    class Plane : public APrimitive{
        public:
            Plane() = default;
            Plane(Math::Point3D origin, Math::Axis axis, float transparency);
            ~Plane();

            DataHits hits(const RayTracer::Ray& ray) override;
            BoundingBox getBoundingBox();
        protected:
        private:
    };
}
