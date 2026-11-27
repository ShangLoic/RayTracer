/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Point3D
*/

#include "Point3D.hpp"
#include "../Matrix/Matrix.hpp"
#include <iostream>

Math::Point3D::Point3D(double x, double y, double z) {
    setX(x);
    setY(y);
    setZ(z);
}

Math::Point3D::~Point3D() {}

Math::Point3D Math::Point3D::operator+(const Math::Vector3D& other) const {
    return Point3D(getX() + other.getX(), getY() + other.getY(), getZ() + other.getZ());
}

Math::Point3D Math::Point3D::operator-(const Math::Vector3D& other) const {
    return Point3D(getX() - other.getX(), getY() - other.getY(), getZ() - other.getZ());
}

Math::Vector3D Math::Point3D::operator+(const Point3D& other) const {
    return Vector3D(getX() + other.getX(), getY() + other.getY(), getZ() + other.getZ());
}

Math::Vector3D Math::Point3D::operator-(const Point3D& other) const {
    return Vector3D(getX() - other.getX(), getY() - other.getY(), getZ() - other.getZ());
}

Math::Point3D Math::Point3D::operator*(const double& other) const {
    return Point3D(getX() + other, getY() + other, getZ() + other);
}

Math::Point3D Math::Point3D::operator*=(const double& other) {
    setX(getX() * other);
    setY(getY() * other);
    setZ(getZ() * other);
    return *this;
}

Math::Point3D Math::Point3D::operator*(const Math::Matrix& other) const
{
    Math::Point3D res;
    double x = getX();
    double y = getY();
    double z = getZ();
    res.setX(other.getMatrix()[0][0] * x + other.getMatrix()[0][1] * y + other.getMatrix()[0][2] * z);
    res.setY(other.getMatrix()[1][0] * x + other.getMatrix()[1][1] * y + other.getMatrix()[1][2] * z);
    res.setZ(other.getMatrix()[2][0] * x + other.getMatrix()[2][1] * y + other.getMatrix()[2][2] * z);
    return res;
}

Math::Point3D Math::Point3D::operator*=(const Math::Matrix& other)
{
    double x = getX();
    double y = getY();
    double z = getZ();
    setX(other.getMatrix()[0][0] * x + other.getMatrix()[0][1] * y + other.getMatrix()[0][2] * z);
    setY(other.getMatrix()[1][0] * x + other.getMatrix()[1][1] * y + other.getMatrix()[1][2] * z);
    setZ(other.getMatrix()[2][0] * x + other.getMatrix()[2][1] * y + other.getMatrix()[2][2] * z);
    return *this;
}

bool Math::Point3D::operator==(const Point3D& other)
{
    if (this->getX() == other.getX() &&
        this->getY() == other.getY() &&
        this->getZ() == other.getZ()) {
        return true;
    }
    return false;
}