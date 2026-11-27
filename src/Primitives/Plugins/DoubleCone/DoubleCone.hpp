#pragma once
#include "../../APrimitive.hpp"
#include <memory>

namespace Primitive {
    class DoubleCone : public APrimitive {
    public:
        DoubleCone() = default;
        DoubleCone(Math::Point3D origin, double radius, double height, float transparency);
        ~DoubleCone();

        DataHits hits(const RayTracer::Ray& ray) override;
        BoundingBox getBoundingBox();

    private:
        Math::Vector3D getConeAxis() const;
        Math::Point3D getApex() const;
    };
}