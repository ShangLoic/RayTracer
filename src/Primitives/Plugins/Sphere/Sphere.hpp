/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Sphere
*/

#pragma once
#include "../../APrimitive.hpp"
#include <memory>

namespace Primitive {
    class Sphere : public APrimitive{
        public:
            Sphere() = default;
            Sphere(Math::Point3D origin, double radius, float transparency);
            ~Sphere();

            DataHits hits(const RayTracer::Ray& ray) override;
            BoundingBox getBoundingBox() override;
        protected:
        private:
    };
}
