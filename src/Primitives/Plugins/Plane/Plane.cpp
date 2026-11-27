/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Plane
*/

#include "Plane.hpp"
#include "Utils/Platform/Platform.hpp"

Primitive::Plane::Plane(Math::Point3D origin, Math::Axis axis, float transparency) {

    setOrigin(origin);
    setName("Plane");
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

Primitive::Plane::~Plane() {}

DataHits Primitive::Plane::hits(const RayTracer::Ray& ray) {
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

    return std::make_tuple(t, intersection, normal);
}

BoundingBox Primitive::Plane::getBoundingBox()
{
    BoundingBox bounding_box;
    constexpr double inf = 1e6;

    Math::Point3D base = getOrigin();
    Math::Vector3D u = getVectorU().normalize() * inf;
    Math::Vector3D v = getVectorV().normalize() * inf;

    Math::Point3D p1 = base + u + v;
    Math::Point3D p2 = base + u - v;
    Math::Point3D p3 = base - u + v;
    Math::Point3D p4 = base - u - v;

    double minX = std::min({p1.getX(), p2.getX(), p3.getX(), p4.getX()});
    double minY = std::min({p1.getY(), p2.getY(), p3.getY(), p4.getY()});
    double minZ = std::min({p1.getZ(), p2.getZ(), p3.getZ(), p4.getZ()});

    double maxX = std::max({p1.getX(), p2.getX(), p3.getX(), p4.getX()});
    double maxY = std::max({p1.getY(), p2.getY(), p3.getY(), p4.getY()});
    double maxZ = std::max({p1.getZ(), p2.getZ(), p3.getZ(), p4.getZ()});

    bounding_box.setMin(Math::Point3D(minX, minY, minZ));
    bounding_box.setMax(Math::Point3D(maxX, maxY, maxZ));
    return bounding_box;
}

extern "C"
{
    RAYTRACER_PLUGIN_EXPORT
    std::unique_ptr<Primitive::IPrimitive> create_Plane()
    {
        return std::make_unique<Primitive::Plane>();
    }
}
