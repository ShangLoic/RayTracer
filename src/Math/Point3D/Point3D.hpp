/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Point3D
*/

#pragma once
#include "../Vector3D/Vector3D.hpp"

namespace Math {
    class Matrix;
    class Point3D : public AMath{
        public:
            Point3D() = default;
            Point3D(double x, double y, double z);
            ~Point3D();

            Point3D operator+(const Vector3D& other) const;     // Créer un nouveau point au nouvel emplacement
            Point3D operator-(const Vector3D& other) const;     // Créer un nouveau point au nouvel emplacement

            Vector3D operator+(const Point3D& other) const;     // Créer un vecteur à partir de deux points
            Vector3D operator-(const Point3D& other) const;     // Créer un vecteur à partir de deux points

            bool operator==(const Point3D& other);

            Point3D operator*(const double& other) const;
            Point3D operator*=(const double& other);

            Point3D operator*(const Math::Matrix& other) const;
            Point3D operator*=(const Math::Matrix& other);
        protected:
        private:
    };
}