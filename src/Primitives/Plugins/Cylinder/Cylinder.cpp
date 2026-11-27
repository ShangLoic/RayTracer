/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Cylinder
*/

#include "Cylinder.hpp"
#include "Utils/Platform/Platform.hpp"

Primitive::Cylinder::Cylinder(Math::Point3D origin, double radius, double height, float transparency)
{
    setOrigin(origin);
    setName("Cylinder");
    setColor(WHITE);
    setRadius(radius);
    setHeight(height);
    setTransparency(transparency);

    setVectorU(Math::Vector3D(radius, 0, 0));
    setVectorV(Math::Vector3D(0, 0, radius));
    setVectorW(Math::Vector3D(0, height * 2, 0)); 
}

Primitive::Cylinder::~Cylinder() {}

Math::Vector3D Primitive::Cylinder::getConeAxis() const {
    return getVectorW().normalize();
}

Math::Point3D Primitive::Cylinder::getApex() const {
    return getOrigin() + getConeAxis() * getHeight();
}

DataHits Primitive::Cylinder::hits(const RayTracer::Ray& ray)
{
    Math::Point3D intersection;
    Math::Vector3D normal;
    
    const Math::Vector3D axis = getConeAxis().normalize();
    const double radius = getRadius();
    const double height = getHeight();
    const Math::Point3D vertex = getOrigin();

    const Math::Vector3D dir = ray.getVector();
    const Math::Vector3D oc = ray.getOrigin() - vertex;

    const double dot_dir_axis = dir.dot(axis);
    const double dot_oc_axis = oc.dot(axis);
    
    const double a = dir.dot(dir) - pow(dot_dir_axis, 2);
    const double b = 2.0 * (dir.dot(oc) - dot_dir_axis * dot_oc_axis);
    const double c = oc.dot(oc) - pow(dot_oc_axis, 2) - radius*radius;
        
    const double discriminant = b*b - 4.0*a*c;
    if (discriminant < 0) return std::make_tuple(-1, intersection, normal);

    const double sqrtDisc = sqrt(discriminant);
    const double t1 = (-b - sqrtDisc) / (2*a);
    const double t2 = (-b + sqrtDisc) / (2*a);

    double t = -1;
    const Math::Point3D p1 = ray.getOrigin() + dir * t1;
    const double h1 = (p1 - getOrigin()).dot(axis);

    if (t1 > 0.001 && h1 <= height && h1 >= -height)
        t = t1;
    const Math::Point3D p2 = ray.getOrigin() + dir * t2;
    const double h2 = (p2 - getOrigin()).dot(axis);
    if (t2 > 0.001 && h2 <= height && h2 >= -height && (t < 0 || t2 < t))
        t = t2;
    const Math::Point3D base_center = getOrigin() + axis * height;
    const Math::Vector3D base_normal = axis;

    const double denom = dir.dot(base_normal);
    if (fabs(denom) > 1e-6) {
        const double t_base = (height - oc.dot(axis)) / dot_dir_axis;
        if (t_base > 0.001) {
            const Math::Point3D p_base = ray.getOrigin() + dir * t_base;
            const Math::Vector3D to_center = p_base - base_center;
            if (to_center.dot(to_center) <= radius*radius && (t < 0 || t_base < t)) {
                t = t_base;
                intersection = p_base;
                normal = base_normal;
                return std::make_tuple(t, intersection, normal);
            }
        }
    }

    const Math::Point3D base_center2 = getOrigin() + axis * -height;
    const Math::Vector3D base_normal2 = -axis;

    const double denom2 = dir.dot(base_normal2);
    if (fabs(denom2) > 1e-6) {
        const double t_base = (-height - oc.dot(axis)) / dot_dir_axis;
        if (t_base > 0.001) {
            const Math::Point3D p_base = ray.getOrigin() + dir * t_base;
            const Math::Vector3D to_center = p_base - base_center2;
            if (to_center.dot(to_center) <= radius*radius && (t < 0 || t_base < t)) {
                t = t_base;
                intersection = p_base;
                normal = base_normal2;
                return std::make_tuple(t, intersection, normal);
            }
        }
    }

    if (t < 0) return std::make_tuple(-1, intersection, normal);

    intersection = ray.getOrigin() + dir * t;
    const Math::Vector3D to_intersection = intersection - vertex;
    const double h = to_intersection.dot(axis);
    
    normal = (to_intersection - axis * h).normalize();

    return std::make_tuple(t, intersection, normal);
}

BoundingBox Primitive::Cylinder::getBoundingBox()
{
    BoundingBox bounding_box;

    Math::Point3D base = getOrigin();
    Math::Vector3D axis = getVectorW().normalize() * getHeight();
    Math::Point3D top = base + axis;
    double r = getRadius();

    Math::Point3D min(
        std::min(base.getX(), top.getX()) - r,
        std::min(base.getY(), top.getY()) - r,
        std::min(base.getZ(), top.getZ()) - r
    );
    Math::Point3D max(
        std::max(base.getX(), top.getX()) + r,
        std::max(base.getY(), top.getY()) + r,
        std::max(base.getZ(), top.getZ()) + r
    );
    bounding_box.setMin(min);
    bounding_box.setMax(max);
    return bounding_box;
}

extern "C"
{
    RAYTRACER_PLUGIN_EXPORT
    std::unique_ptr<Primitive::IPrimitive> create_Cylinder()
    {
        return std::make_unique<Primitive::Cylinder>();
    }
}
