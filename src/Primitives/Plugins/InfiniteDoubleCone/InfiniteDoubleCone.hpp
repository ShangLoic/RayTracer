#pragma once
#include "../../APrimitive.hpp"
#include <memory>

namespace Primitive {
    class InfiniteDoubleCone : public APrimitive {
    public:
        InfiniteDoubleCone() = default;
        InfiniteDoubleCone(Math::Point3D origin, double radius, double height, float transparency);
        ~InfiniteDoubleCone();

        DataHits hits(const RayTracer::Ray& ray) override;
        BoundingBox getBoundingBox();
    private:        
        Math::Vector3D getConeAxis() const;
        Math::Point3D getApex() const;
    };
}