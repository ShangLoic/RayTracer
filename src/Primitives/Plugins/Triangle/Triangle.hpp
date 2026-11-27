/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Triangle
*/

#pragma once
#include "../../APrimitive.hpp"
#include <memory>
#include "../../../Utils/Enums.hpp"

namespace Primitive {
    class Triangle : public APrimitive{
        public:
            Triangle() = default;
            Triangle(Math::Point3D v0, Math::Point3D v1, Math::Point3D v2, Math::Vector3D normalOverride);
            ~Triangle() {};

            DataHits hits(const RayTracer::Ray& ray) override;
            BoundingBox getBoundingBox() override;
        protected:
        private:
    };
}
