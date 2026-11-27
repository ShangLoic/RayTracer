/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Disk
*/

#include "Disk.hpp"
#include "Utils/Platform/Platform.hpp"

Primitive::Disk::Disk(Math::Point3D origin, Math::Axis axis, double radius, float transparency) {

    setOrigin(origin);
    setRadius(radius);
    setName("Disk");
    setColor(WHITE);
    setTransparency(transparency);
    switch (axis) {
        case Math::X:
            setVectorU(Math::Vector3D(0, 0, 1));
            setVectorV(Math::Vector3D(0, 1, 0));
            setVectorW(Math::Vector3D(0, 0, 0));
            break;
        case Math::Y:
            setVectorU(Math::Vector3D(1, 0, 0));
            setVectorV(Math::Vector3D(0, 0, 1));
            setVectorW(Math::Vector3D(0, 0, 0));
            break;
        case Math::Z:
            setVectorU(Math::Vector3D(1, 0, 0));
            setVectorV(Math::Vector3D(0, 1, 0));
            setVectorW(Math::Vector3D(0, 0, 0));
            break;
        default:
            break;
    }
}

Primitive::Disk::~Disk() {}

DataHits Primitive::Disk::hits(const RayTracer::Ray& ray) {
    Math::Vector3D planeNormal = Math::Vector3D(
        getVectorU().getY() * getVectorV().getZ() - getVectorU().getZ() * getVectorV().getY(),
        getVectorU().getZ() * getVectorV().getX() - getVectorU().getX() * getVectorV().getZ(),
        getVectorU().getX() * getVectorV().getY() - getVectorU().getY() * getVectorV().getX()
    );
    float denominator = planeNormal.dot(ray.getVector());
    Math::Point3D intersection = {0, 0, 0};
    Math::Vector3D normal = {0, 0, 0};

    if (fabs(denominator) < 1e-6)
        return std::make_tuple(-1, intersection, normal);

    Math::Vector3D rayToPlane = getOrigin() - ray.getOrigin();
    float t = rayToPlane.dot(planeNormal) / denominator;

    if (t < 0)
        return std::make_tuple(-1, intersection, normal);

    intersection = ray.getOrigin() + (ray.getVector() * t);
    normal = planeNormal.normalize();

    double radius = getRadius();
    Math::Vector3D ToCenter = intersection - getOrigin();
    if (ToCenter.length() > radius) {
        return std::make_tuple(-1, intersection, normal);
    }

    return std::make_tuple(t, intersection, normal);
}

BoundingBox Primitive::Disk::getBoundingBox()
{
    BoundingBox bounding_box;

    Math::Point3D center = getOrigin();
    double r = getRadius();

    Math::Point3D min(
        center.getX() - r,
        center.getY() - r,
        center.getZ() - r
    );
    Math::Point3D max(
        center.getX() + r,
        center.getY() + r,
        center.getZ() + r
    );
    bounding_box.setMin(min);
    bounding_box.setMax(max);
    return bounding_box;
}
extern "C"
{
    RAYTRACER_PLUGIN_EXPORT
    std::unique_ptr<Primitive::IPrimitive> create_Disk()
    {
        return std::make_unique<Primitive::Disk>();
    }
}
