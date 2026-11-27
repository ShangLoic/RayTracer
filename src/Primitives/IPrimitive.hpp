/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** IPrimitive
*/

#pragma once
#include "../RayTracer/Ray.hpp"
#include <iostream>
#include "../Math/Color/Color.hpp"
#include "../BVH/BoundingBox/BoundingBox.hpp"

using DataHits = std::tuple<double, Math::Point3D, Math::Vector3D>;

namespace Primitive {
    class IPrimitive {
        public:
            virtual ~IPrimitive() {};

            virtual DataHits hits(const RayTracer::Ray& ray) = 0;

            virtual void translate(Math::Vector3D vector) = 0;
            virtual void rotate(Math::Rotation3D rotation) = 0;
            virtual void scale(double scale) = 0;

            virtual IPrimitive &setOrigin(Math::Point3D origin) = 0;
            virtual IPrimitive &setVectorU(Math::Vector3D vector) = 0;
            virtual IPrimitive &setVectorV(Math::Vector3D vector) = 0;
            virtual IPrimitive &setVectorW(Math::Vector3D vector) = 0;
            virtual IPrimitive &setColor(Color color) = 0;
            virtual IPrimitive &setRadius(double radius) = 0;
            virtual IPrimitive &setHeight(double height) = 0;
            virtual IPrimitive &setName(std::string name) = 0;
            virtual IPrimitive &setTransparency(float transparency) = 0;
            virtual IPrimitive &setvs(Math::Point3D v0, Math::Point3D v1, Math::Point3D v2) = 0;
            virtual IPrimitive &setNormal(Math::Vector3D normal) = 0;

            virtual BoundingBox getBoundingBox() = 0;
            virtual Math::Point3D getOrigin() const = 0;
            virtual Math::Vector3D getVectorU() const = 0;
            virtual Math::Vector3D getVectorV() const = 0;
            virtual Math::Vector3D getVectorW() const = 0;
            virtual Color getColor() = 0;
            virtual double getRadius() const = 0;
            virtual double getHeight() const = 0;
            virtual std::string getName() const = 0;
            virtual float getTransparency() const = 0;
            virtual Math::Point3D &getv0() = 0;
            virtual Math::Point3D &getv1() = 0;
            virtual Math::Point3D &getv2() = 0;
            virtual Math::Vector3D &getNormal() = 0;

            virtual bool operator==(std::weak_ptr<Primitive::IPrimitive> prim) = 0;
        protected:
        private:
    };
}
