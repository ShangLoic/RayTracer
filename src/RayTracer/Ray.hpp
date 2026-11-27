/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Ray
*/

#pragma once
#include "../Math/Point3D/Point3D.hpp"

namespace RayTracer {
    class Ray {
        public:
            Ray() = default;
            Ray(Math::Point3D point3D, Math::Vector3D vector3D);
            ~Ray();

            void setOrigin(Math::Point3D origin);
            Math::Point3D getOrigin() const;

            void setVector(Math::Vector3D vector);
            Math::Vector3D getVector() const;
        protected:
        private:
            Math::Point3D _origin;
            Math::Vector3D _vector;
    };
}
