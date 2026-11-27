/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** InfiniteCone
*/

#include "InfiniteCone.hpp"
#include "Utils/Platform/Platform.hpp"

Primitive::InfiniteCone::InfiniteCone(Math::Point3D origin, double radius, double height, float transparency) {
    setRadius(radius);
    setHeight(height);
    setOrigin(origin);
    setName("InfiniteCone");
    setColor(WHITE);
    setTransparency(transparency);

    setVectorU(Math::Vector3D(radius, 0, 0));
    setVectorV(Math::Vector3D(0, 0, radius));
    setVectorW(Math::Vector3D(0, height, 0));
}

Primitive::InfiniteCone::~InfiniteCone() {}

Math::Vector3D Primitive::InfiniteCone::getConeAxis() const {
    return getVectorW().normalize();
}

Math::Point3D Primitive::InfiniteCone::getApex() const {
    return getOrigin() + getConeAxis() * getHeight();
}

DataHits Primitive::InfiniteCone::hits(const RayTracer::Ray& ray)
{
    Math::Point3D intersection;
    Math::Vector3D normal;
    
    const Math::Vector3D axis = getConeAxis().normalize();
    const double radius = getRadius();
    const double height = getHeight();
    const double k = radius / height;
    const Math::Point3D vertex = getOrigin();

    const Math::Vector3D dir = ray.getVector();
    const Math::Vector3D oc = ray.getOrigin() - vertex;

    const double dot_dir_axis = dir.dot(axis);
    const double dot_oc_axis = oc.dot(axis);
    
    const double a = dir.dot(dir) - (1.0 + k*k) * pow(dot_dir_axis, 2);
    if (fabs(a) < 1e-12) return std::make_tuple(-1, intersection, normal);
    
    const double b = 2.0 * (dir.dot(oc) - (1.0 + k*k) * dot_dir_axis * dot_oc_axis);
    const double c = oc.dot(oc) - (1.0 + k*k) * pow(dot_oc_axis, 2);
    
    const double discriminant = b*b - 4.0*a*c;
    if (discriminant < 0) return std::make_tuple(-1, intersection, normal);

    const double sqrtDisc = sqrt(discriminant);
    const double t1 = (-b - sqrtDisc) / (2*a);
    const double t2 = (-b + sqrtDisc) / (2*a);

    double t = -1;
    const Math::Point3D p1 = ray.getOrigin() + dir * t1;
    const double h1 = (p1 - getOrigin()).dot(axis);

    if (t1 > 0.001 && h1 >= 0) {
        t = t1;
    }
    const Math::Point3D p2 = ray.getOrigin() + dir * t2;
    const double h2 = (p2 - getOrigin()).dot(axis);
    if (t2 > 0.001 && h2 >= 0 && (t < 0 || t2 < t)) {
        t = t2;
    }

    if (t < 0) return std::make_tuple(-1, intersection, normal);

    intersection = ray.getOrigin() + dir * t;
    const Math::Vector3D to_intersection = intersection - vertex;
    const double h = to_intersection.dot(axis);
    
    normal = (to_intersection - axis * (h * (1.0 + k*k))).normalize();

    return std::make_tuple(t, intersection, normal);
}

BoundingBox Primitive::InfiniteCone::getBoundingBox()
{
    BoundingBox bounding_box;
    constexpr double max_height = 1e6;

    Math::Point3D base = getOrigin();
    Math::Vector3D axis = getVectorW().normalize();
    Math::Vector3D scaled_axis = axis * max_height;
    double r = getRadius() * (max_height / getHeight());
    Math::Point3D far_apex = base + scaled_axis;

    Math::Point3D min(
        std::min(base.getX(), far_apex.getX()) - r,
        std::min(base.getY(), far_apex.getY()) - r,
        std::min(base.getZ(), far_apex.getZ()) - r
    );
    Math::Point3D max(
        std::max(base.getX(), far_apex.getX()) + r,
        std::max(base.getY(), far_apex.getY()) + r,
        std::max(base.getZ(), far_apex.getZ()) + r
    );

    bounding_box.setMin(min);
    bounding_box.setMax(max);
    return bounding_box;
}


extern "C"
{
    RAYTRACER_PLUGIN_EXPORT
    std::unique_ptr<Primitive::IPrimitive> create_InfiniteCone()
    {
        return std::make_unique<Primitive::InfiniteCone>();
    }
}