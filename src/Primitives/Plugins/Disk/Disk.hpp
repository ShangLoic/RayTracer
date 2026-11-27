/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Disk
*/

#pragma once
#include "../../APrimitive.hpp"
#include <memory>
#include "../../../Utils/Enums.hpp"

namespace Primitive {
    class Disk : public APrimitive{
        public:
            Disk() = default;
            Disk(Math::Point3D origin, Math::Axis axis, double radius, float transparency);
            ~Disk();

            DataHits hits(const RayTracer::Ray& ray) override;
            BoundingBox getBoundingBox() override;
        protected:
        private:
    };
}
