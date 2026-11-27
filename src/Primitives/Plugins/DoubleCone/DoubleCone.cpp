/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** DoubleCone
*/

#include "DoubleCone.hpp"
#include "Utils/Platform/Platform.hpp"

Primitive::DoubleCone::DoubleCone(Math::Point3D origin, double radius, double height, float transparency) {
    setRadius(radius);
    setHeight(height);
    setOrigin(origin);
    setName("DoubleCone");
    setColor(WHITE);
    setTransparency(transparency);

    setVectorU(Math::Vector3D(radius, 0, 0));
    setVectorV(Math::Vector3D(0, 0, radius));
    setVectorW(Math::Vector3D(0, height, 0)); 
}

Primitive::DoubleCone::~DoubleCone()
{
}

Math::Vector3D Primitive::DoubleCone::getConeAxis() const {
    return getVectorW().normalize();
}

Math::Point3D Primitive::DoubleCone::getApex() const {
    return getOrigin() + getConeAxis() * getHeight();
}

DataHits Primitive::DoubleCone::hits(const RayTracer::Ray& ray) {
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
    
    normal = (to_intersection - axis * (h * (1.0 + k*k))).normalize();

    return std::make_tuple(t, intersection, normal);
}

BoundingBox Primitive::DoubleCone::getBoundingBox()
{
    BoundingBox bounding_box;

    Math::Point3D base = getOrigin();
    Math::Vector3D axis = getVectorW().normalize() * getHeight();
    Math::Point3D top = base + axis;
    Math::Point3D bottom = base - axis;
    double r = getRadius();

    Math::Point3D min(
        std::min({top.getX(), bottom.getX()}) - r,
        std::min({top.getY(), bottom.getY()}) - r,
        std::min({top.getZ(), bottom.getZ()}) - r
    );
    Math::Point3D max(
        std::max({top.getX(), bottom.getX()}) + r,
        std::max({top.getY(), bottom.getY()}) + r,
        std::max({top.getZ(), bottom.getZ()}) + r
    );
    bounding_box.setMin(min);
    bounding_box.setMax(max);
    return bounding_box;
}


extern "C"
{
    RAYTRACER_PLUGIN_EXPORT
    std::unique_ptr<Primitive::IPrimitive> create_DoubleCone()
    {
        return std::make_unique<Primitive::DoubleCone>();
    }
}
