#pragma once
#include "../../APrimitive.hpp"
#include <memory>

namespace Primitive {
    class InfiniteCone : public APrimitive {
    public:
        InfiniteCone() = default;
        InfiniteCone(Math::Point3D origin, double radius, double height, float transparency);
        ~InfiniteCone();

        DataHits hits(const RayTracer::Ray& ray) override;
        BoundingBox getBoundingBox();
    private:
        Math::Vector3D getConeAxis() const;
        Math::Point3D getApex() const;
    };
}