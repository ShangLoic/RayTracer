/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Math
*/

#pragma once
#include "../Rotation3D/Rotation3D.hpp"

namespace Math {
    class Matrix;
    class Vector3D : public AMath {
        public:
            Vector3D() = default;
            Vector3D(double x, double y, double z);
            ~Vector3D();
            Math::Vector3D normalize();                     // Produit scalaire
            Math::Vector3D cross(const Vector3D& other) const;//produit vectoriel

            double length() const;                          // Norme
            double dot(const Vector3D& other) const;   
            
            Vector3D operator-() const;    // Produit scalaire

            Vector3D operator+(const Vector3D& other) const;
            Vector3D &operator+=(const Vector3D& other);
            Vector3D operator-(const Vector3D& other) const;
            Vector3D &operator-=(const Vector3D& other);
            Vector3D operator*(const Vector3D& other) const;
            Vector3D &operator*=(const Vector3D& other);
            Vector3D operator/(const Vector3D& other) const;
            Vector3D &operator/=(const Vector3D& other);

            Vector3D operator*(const double& value) const;
            Vector3D &operator*=(const double& value);
            Vector3D operator/(const double& value) const;
            Vector3D &operator/=(const double& value);

            Vector3D operator*(const Math::Matrix& other) const;
            Vector3D operator*=(const Math::Matrix& other);
        private:
    };
};
