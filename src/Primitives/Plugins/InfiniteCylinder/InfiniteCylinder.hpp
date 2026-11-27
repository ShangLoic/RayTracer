/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** InfiniteCylinder header
*/

#pragma once

#include "../../APrimitive.hpp"
#include "../../../Utils/Enums.hpp"
#include "RayTracer/Ray.hpp"
#include <memory>

namespace Primitive {
    class InfiniteCylinder : public APrimitive {
        public:
            InfiniteCylinder(Math::Point3D origin = {0, 0, 0}, double radius = 1.0, float transparency = 0);
            ~InfiniteCylinder();
            DataHits hits(const RayTracer::Ray &ray) override;
            BoundingBox getBoundingBox();
        private:
            Math::Vector3D getConeAxis() const;
            Math::Point3D getApex() const;
    };
}
