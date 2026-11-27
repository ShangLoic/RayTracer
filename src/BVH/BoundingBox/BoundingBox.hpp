/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** BoundingBox
*/

#ifndef BOUNDINGBOX_HPP_
#define BOUNDINGBOX_HPP_

#include "../../Math/Point3D/Point3D.hpp"
#include "../../RayTracer/Ray.hpp"
#include <memory>
#include <vector>

namespace Primitive {
    class IPrimitive;
}

class BoundingBox {
    public:
        BoundingBox() = default;
        BoundingBox(Math::Point3D min, Math::Point3D max);
        ~BoundingBox();

        void setMin(Math::Point3D min);
        Math::Point3D getMin() const;

        void setMax(Math::Point3D max);
        Math::Point3D getMax() const;

        float getCenterX() const;
        float getCenterY() const;
        float getCenterZ() const;
        bool hit(RayTracer::Ray ray);

        static bool compareAxisX(const std::shared_ptr<Primitive::IPrimitive>& a, const std::shared_ptr<Primitive::IPrimitive>& b);
        static bool compareAxisY(const std::shared_ptr<Primitive::IPrimitive>& a, const std::shared_ptr<Primitive::IPrimitive>& b);
        static bool compareAxisZ(const std::shared_ptr<Primitive::IPrimitive>& a, const std::shared_ptr<Primitive::IPrimitive>& b);
        static BoundingBox calculateBBox(const std::vector<std::shared_ptr<Primitive::IPrimitive>>& primitives);
        static BoundingBox merge(const BoundingBox& a, const BoundingBox& b);
    protected:
    private:
        Math::Point3D _min;
        Math::Point3D _max;

};

#endif /* !BOUNDINGBOX_HPP_ */
