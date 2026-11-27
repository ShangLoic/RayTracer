/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Cylinder header
*/

#pragma once

#include "../../APrimitive.hpp"
#include "../../../Utils/Enums.hpp"
#include "RayTracer/Ray.hpp"
#include <memory>

namespace Primitive {
    class Cylinder : public APrimitive {
        public:
            Cylinder(Math::Point3D origin = {0, 0, 0}, double radius = 1.0, double height = 1.0, float transparency = 0);
            ~Cylinder();
            DataHits hits(const RayTracer::Ray &ray) override;
            BoundingBox getBoundingBox() override;

        private:
            Math::Vector3D getConeAxis() const;
            Math::Point3D getApex() const;
    };
}
