/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** InfiniteCylinder
*/

#include "InfiniteCylinder.hpp"
#include "Utils/Platform/Platform.hpp"

Primitive::InfiniteCylinder::InfiniteCylinder(Math::Point3D origin, double radius, float transparency)
{
    setOrigin(origin);
    setName("InfiniteCylinder");
    setColor(WHITE);
    setRadius(radius);
    setTransparency(transparency);

    setVectorU(Math::Vector3D(radius, 0, 0));
    setVectorV(Math::Vector3D(0, 0, radius));
    setVectorW(Math::Vector3D(0, 1, 0));
}

Primitive::InfiniteCylinder::~InfiniteCylinder() {}


Math::Vector3D Primitive::InfiniteCylinder::getConeAxis() const {
    return getVectorW().normalize();
}

Math::Point3D Primitive::InfiniteCylinder::getApex() const {
    return getOrigin() + getConeAxis() * getHeight();
}

DataHits Primitive::InfiniteCylinder::hits(const RayTracer::Ray& ray)
{
    Math::Point3D intersection;
    Math::Vector3D normal;

    const Math::Vector3D axis = getConeAxis().normalize();
    const double radius = getRadius();
    const Math::Point3D vertex = getOrigin();

    const Math::Vector3D dir = ray.getVector();
    const Math::Vector3D oc = ray.getOrigin() - vertex;

    const double dot_dir_axis = dir.dot(axis);
    const double dot_oc_axis = oc.dot(axis);

    const double a = dir.dot(dir) - pow(dot_dir_axis, 2);
    const double b = 2.0 * (dir.dot(oc) - dot_dir_axis * dot_oc_axis);
    const double c = oc.dot(oc) - pow(dot_oc_axis, 2) - radius * radius;

    const double discriminant = b * b - 4.0 * a * c;
    if (discriminant < 0) return std::make_tuple(-1, intersection, normal);

    const double sqrtDisc = sqrt(discriminant);
    const double t1 = (-b - sqrtDisc) / (2 * a);
    const double t2 = (-b + sqrtDisc) / (2 * a);

    double t = -1;
    if (t1 > 0.001) {
        const Math::Point3D p1 = ray.getOrigin() + dir * t1;
        const Math::Vector3D radial_vec1 = (p1 - vertex) - axis * (dot_oc_axis + t1 * dot_dir_axis);
        if (radial_vec1.dot(radial_vec1) <= radius * radius + 1e-6)
            t = t1;
    }

    if (t2 > 0.001 && (t < 0 || t2 < t)) {
        const Math::Point3D p2 = ray.getOrigin() + dir * t2;
        const Math::Vector3D radial_vec2 = (p2 - vertex) - axis * (dot_oc_axis + t2 * dot_dir_axis);
        if (radial_vec2.dot(radial_vec2) <= radius * radius + 1e-6)
            t = t2;
    }

    if (t < 0) return std::make_tuple(-1, intersection, normal);

    intersection = ray.getOrigin() + dir * t;
    const Math::Vector3D to_intersection = intersection - vertex;
    const double h = to_intersection.dot(axis);

    normal = (to_intersection - axis * h).normalize();
    return std::make_tuple(t, intersection, normal);
}

BoundingBox Primitive::InfiniteCylinder::getBoundingBox()
{
    BoundingBox bounding_box;
    constexpr double max_length = 1e6;
    Math::Point3D base = getOrigin();
    Math::Vector3D axis = getVectorW().normalize();
    Math::Vector3D scaled_axis = axis * max_length;
    Math::Point3D p1 = base - scaled_axis;
    Math::Point3D p2 = base + scaled_axis;
    double r = getRadius();

    Math::Point3D min(
        std::min(p1.getX(), p2.getX()) - r,
        std::min(p1.getY(), p2.getY()) - r,
        std::min(p1.getZ(), p2.getZ()) - r
    );
    Math::Point3D max(
        std::max(p1.getX(), p2.getX()) + r,
        std::max(p1.getY(), p2.getY()) + r,
        std::max(p1.getZ(), p2.getZ()) + r
    );
    bounding_box.setMin(min);
    bounding_box.setMax(max);
    return bounding_box;
}

extern "C"
{
    RAYTRACER_PLUGIN_EXPORT
    std::unique_ptr<Primitive::IPrimitive> create_InfiniteCylinder()
    {
        return std::make_unique<Primitive::InfiniteCylinder>();
    }
}
