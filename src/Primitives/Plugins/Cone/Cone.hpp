#pragma once
#include "../../APrimitive.hpp"
#include <memory>

namespace Primitive {
    class Cone : public APrimitive {
    public:
        Cone() = default;
        Cone(Math::Point3D origin, double radius, double height, float transparency);
        ~Cone();

        DataHits hits(const RayTracer::Ray& ray) override;
        BoundingBox getBoundingBox() override;

    private:
        Math::Vector3D getConeAxis() const;
        Math::Point3D getApex() const;
    };
}