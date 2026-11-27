/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** BoundingBox
*/

#include "BoundingBox.hpp"
#include "../../Primitives/IPrimitive.hpp"

BoundingBox::BoundingBox(Math::Point3D min, Math::Point3D max) {
    setMin(min);
    setMax(max);
}

BoundingBox::~BoundingBox() {}

void BoundingBox::setMin(Math::Point3D min) {
    _min = min;
}

Math::Point3D BoundingBox::getMin() const {
    return _min;
}

void BoundingBox::setMax(Math::Point3D max) {
    _max = max;
}

Math::Point3D BoundingBox::getMax() const {
    return _max;
}

float BoundingBox::getCenterX() const {
    return (_min.getX() + _max.getX()) * 0.5f;
}
float BoundingBox::getCenterY() const {
    return (_min.getY() + _max.getY()) * 0.5f;
}
float BoundingBox::getCenterZ() const {
    return (_min.getZ() + _max.getZ()) * 0.5f;
}

bool BoundingBox::compareAxisX(const std::shared_ptr<Primitive::IPrimitive>& a, const std::shared_ptr<Primitive::IPrimitive>& b) {
    return a.get()->getBoundingBox().getCenterX() < b.get()->getBoundingBox().getCenterX();
}
bool BoundingBox::compareAxisY(const std::shared_ptr<Primitive::IPrimitive>& a, const std::shared_ptr<Primitive::IPrimitive>& b) {
    return a.get()->getBoundingBox().getCenterY() < b.get()->getBoundingBox().getCenterY();
}
bool BoundingBox::compareAxisZ(const std::shared_ptr<Primitive::IPrimitive>& a, const std::shared_ptr<Primitive::IPrimitive>& b) {
    return a.get()->getBoundingBox().getCenterZ() < b.get()->getBoundingBox().getCenterZ();
}

BoundingBox BoundingBox::calculateBBox(const std::vector<std::shared_ptr<Primitive::IPrimitive>>& primitives) {
    if (primitives.empty())
        return BoundingBox();
    BoundingBox bbox = primitives[0]->getBoundingBox();
    for (size_t i = 1; i < primitives.size(); ++i)
        bbox = BoundingBox::merge(bbox, primitives[i]->getBoundingBox());

    return bbox;
}

BoundingBox BoundingBox::merge(const BoundingBox& a, const BoundingBox& b) {
    Math::Point3D minPoint(
        std::min(a._min.getX(), b._min.getX()),
        std::min(a._min.getY(), b._min.getY()),
        std::min(a._min.getZ(), b._min.getZ())
    );
    Math::Point3D maxPoint(
        std::max(a._max.getX(), b._max.getX()),
        std::max(a._max.getY(), b._max.getY()),
        std::max(a._max.getZ(), b._max.getZ())
    );
    return BoundingBox(minPoint, maxPoint);
}

bool BoundingBox::hit(RayTracer::Ray ray) {
    double tMin = 0.001;
    double tMax = std::numeric_limits<double>::infinity();

    for (int i = 0; i < 3; ++i) {
        double originCoord, dirCoord, minCoord, maxCoord;

        if (i == 0) {
            originCoord = ray.getOrigin().getX();
            dirCoord = ray.getVector().getX();
            minCoord = _min.getX();
            maxCoord = _max.getX();
        } else if (i == 1) {
            originCoord = ray.getOrigin().getY();
            dirCoord = ray.getVector().getY();
            minCoord = _min.getY();
            maxCoord = _max.getY();
        } else {
            originCoord = ray.getOrigin().getZ();
            dirCoord = ray.getVector().getZ();
            minCoord = _min.getZ();
            maxCoord = _max.getZ();
        }

        double invD = 1.0 / dirCoord;
        double t0 = (minCoord - originCoord) * invD;
        double t1 = (maxCoord - originCoord) * invD;

        if (invD < 0.0)
            std::swap(t0, t1);

        tMin = std::max(tMin, t0);
        tMax = std::min(tMax, t1);

        if (tMax <= tMin)
            return false;
    }
    return true;
}