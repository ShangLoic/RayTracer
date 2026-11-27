/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Triangle
*/

#include "Triangle.hpp"
#include "Utils/Platform/Platform.hpp"

Primitive::Triangle::Triangle(Math::Point3D v0, Math::Point3D v1, Math::Point3D v2, Math::Vector3D normalOverride)
{
    setName("Triangle");
    setColor(WHITE);

    setvs(v0, v1, v2);
    setNormal(normalOverride.normalize());
}

DataHits Primitive::Triangle::hits(const RayTracer::Ray& ray) {
    Math::Vector3D edge1, edge2;
    edge1 = getv1() - getv0();
    edge2 = getv2() - getv0();
    Math::Vector3D h = ray.getVector().cross(edge2);
    float det = edge1.dot(h);

    if (fabs(det) < 1e-8)
        return std::make_tuple(-1, Math::Point3D(), Math::Vector3D());


    float invDet = 1.0 / det;
    Math::Vector3D s = ray.getOrigin() - getv0();
    float u = invDet * s.dot(h);

    if (u < 0.0 || u > 1.0)
        return std::make_tuple(-1, Math::Point3D(), Math::Vector3D());

    Math::Vector3D q = s.cross(edge1);
    float v = invDet * ray.getVector().dot(q);

    if (v < 0.0 || (u + v) > 1.0)
        return std::make_tuple(-1, Math::Point3D(), Math::Vector3D());

    float t = invDet * edge2.dot(q);

    if (t < 1e-5)
        return std::make_tuple(-1, Math::Point3D(), Math::Vector3D());

    Math::Point3D intersection = ray.getOrigin() + ray.getVector() * t;

    return std::make_tuple(t, intersection, getNormal());
}

BoundingBox Primitive::Triangle::getBoundingBox()
{
    BoundingBox bounding_box;

    double minX = std::min({ getv0().getX(), getv1().getX(), getv2().getX() });
    double minY = std::min({ getv0().getY(), getv1().getY(), getv2().getY() });
    double minZ = std::min({ getv0().getZ(), getv1().getZ(), getv2().getZ() });

    double maxX = std::max({ getv0().getX(), getv1().getX(), getv2().getX() });
    double maxY = std::max({ getv0().getY(), getv1().getY(), getv2().getY() });
    double maxZ = std::max({ getv0().getZ(), getv1().getZ(), getv2().getZ() });

    bounding_box.setMin(Math::Point3D(minX, minY, minZ));
    bounding_box.setMax(Math::Point3D(maxX, maxY, maxZ));

    return bounding_box;
}


extern "C" {
    RAYTRACER_PLUGIN_EXPORT
    std::unique_ptr<Primitive::IPrimitive> create_Triangle() {
        return std::make_unique<Primitive::Triangle>();
    }
}