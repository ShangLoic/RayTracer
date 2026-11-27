/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Sphere
*/

#include "Sphere.hpp"
#include "Utils/Platform/Platform.hpp"

Primitive::Sphere::Sphere(Math::Point3D origin, double radius, float transparency) {
    setOrigin(origin);
    setRadius(radius);
    setName("Sphere");
    setVectorU(Math::Vector3D(radius, 0, 0));
    setVectorV(Math::Vector3D(0, radius, 0));
    setVectorW(Math::Vector3D(0, 0, radius));
    setColor(WHITE);
    setTransparency(transparency);
}

Primitive::Sphere::~Sphere() {}

DataHits Primitive::Sphere::hits(const RayTracer::Ray& ray) {
    Math::Vector3D oc = ray.getOrigin() - getOrigin();
    Math::Point3D intersection = {0, 0, 0};
    Math::Vector3D normal = {0, 0, 0};

    double a = ray.getVector().dot(ray.getVector());
    double b = 2.0 * ray.getVector().dot(oc);
    double c = oc.dot(oc) - pow(getRadius(), 2);
    double discriminant = b * b - 4.0 * a * c;

    if (discriminant < 0)
        return std::make_tuple(-1, intersection, normal);

    double sqrtDisc = sqrt(discriminant);
    double t1 = (-b - sqrtDisc) / (2.0 * a);
    double t2 = (-b + sqrtDisc) / (2.0 * a);

    double t = -1;
    if (t1 > 0.001 && t2 > 0.001) {
        t = std::min(t1, t2);
    } else if (t1 > 0.001) {
        t = t1;
    } else if (t2 > 0.001) {
        t = t2;
    }
    if (t < 0) {
        return std::make_tuple(-1, intersection, normal);
    }

    intersection = ray.getOrigin() + (ray.getVector() * t);
    normal = (intersection - getOrigin()).normalize();

    return std::make_tuple(t, intersection, normal);
}

BoundingBox Primitive::Sphere::getBoundingBox()
{
    BoundingBox bounding_box;
    const Math::Point3D origin = getOrigin();
    const double r = getRadius();

    Math::Point3D min(
        origin.getX() - r,
        origin.getY() - r,
        origin.getZ() - r
    );
    Math::Point3D max(
        origin.getX() + r,
        origin.getY() + r,
        origin.getZ() + r
    );

    bounding_box.setMin(min);
    bounding_box.setMax(max);
    return bounding_box;
}


extern "C"
{
    RAYTRACER_PLUGIN_EXPORT
    std::unique_ptr<Primitive::IPrimitive> create_Sphere()
    {
        return std::make_unique<Primitive::Sphere>();
    }
}
