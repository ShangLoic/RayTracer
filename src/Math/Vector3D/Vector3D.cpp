/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Math
*/

#include "Vector3D.hpp"
#include "../Matrix/Matrix.hpp"

Math::Vector3D::Vector3D(double x, double y, double z) {
    setX(x);
    setY(y);
    setZ(z);
}

Math::Vector3D::~Vector3D() {}

double Math::Vector3D::length() const {
    return sqrt(pow(getX(), 2) + pow(getY(), 2) + pow(getZ(), 2));
}

Math::Vector3D Math::Vector3D::operator+(const Vector3D& other) const {
    return Vector3D(getX() + other.getX(), getY() + other.getY(), getZ() + other.getZ());
}

Math::Vector3D &Math::Vector3D::operator+=(const Vector3D& other) {
    setX(getX() + other.getX());
    setY(getY() + other.getY());
    setZ(getZ() + other.getZ());
    return *this;
}

Math::Vector3D Math::Vector3D::operator-(const Vector3D& other) const {
    return Vector3D(getX() - other.getX(), getY() - other.getY(), getZ() - other.getZ());
}

Math::Vector3D &Math::Vector3D::operator-=(const Vector3D& other) {
    setX(getX() - other.getX());
    setY(getY() - other.getY());
    setZ(getZ() - other.getZ());
    return *this;
}

Math::Vector3D Math::Vector3D::operator*(const Vector3D& other) const {
    return Vector3D(getX() * other.getX(), getY() * other.getY(), getZ() * other.getZ());
}

Math::Vector3D &Math::Vector3D::operator*=(const Vector3D& other) {
    setX(getX() * other.getX());
    setY(getY() * other.getY());
    setZ(getZ() * other.getZ());
    return *this;
}

Math::Vector3D Math::Vector3D::operator/(const Vector3D& other) const {
    return Vector3D(getX() / other.getX(), getY() / other.getY(), getZ() / other.getZ());
}

Math::Vector3D &Math::Vector3D::operator/=(const Vector3D& other) {
    setX(getX() / other.getX());
    setY(getY() / other.getY());
    setZ(getZ() / other.getZ());
    return *this;
}

Math::Vector3D Math::Vector3D::operator*(const double& value) const {
    return Vector3D(getX() * value, getY() * value, getZ() * value);
}

Math::Vector3D &Math::Vector3D::operator*=(const double& value) {
    setX(getX() * value);
    setY(getY() * value);
    setZ(getZ() * value);
    return *this;
}

Math::Vector3D Math::Vector3D::operator/(const double& value) const {
    return Vector3D(getX() / value, getY() / value, getZ() / value);
}

Math::Vector3D &Math::Vector3D::operator/=(const double& value) {
    setX(getX() / value);
    setY(getY() / value);
    setZ(getZ() / value);
    return *this;
}

double Math::Vector3D::dot(const Math::Vector3D& other) const{
    return (getX() * other.getX()) + (getY() * other.getY()) + (getZ() * other.getZ());
}

Math::Vector3D Math::Vector3D::operator*(const Math::Matrix& other) const
{
    Math::Vector3D res;
    double x = getX();
    double y = getY();
    double z = getZ();
    res.setX(other.getMatrix()[0][0] * x + other.getMatrix()[0][1] * y + other.getMatrix()[0][2] * z);
    res.setY(other.getMatrix()[1][0] * x + other.getMatrix()[1][1] * y + other.getMatrix()[1][2] * z);
    res.setZ(other.getMatrix()[2][0] * x + other.getMatrix()[2][1] * y + other.getMatrix()[2][2] * z);
    return res;
}

Math::Vector3D Math::Vector3D::operator*=(const Math::Matrix& other)
{
    double x = getX();
    double y = getY();
    double z = getZ();
    setX(other.getMatrix()[0][0] * x + other.getMatrix()[0][1] * y + other.getMatrix()[0][2] * z);
    setY(other.getMatrix()[1][0] * x + other.getMatrix()[1][1] * y + other.getMatrix()[1][2] * z);
    setZ(other.getMatrix()[2][0] * x + other.getMatrix()[2][1] * y + other.getMatrix()[2][2] * z);
    return *this;
}

Math::Vector3D Math::Vector3D::normalize() {
    double x = getX();
    double y = getY();
    double z = getZ();
    double length = std::sqrt(x * x + y * y + z * z);
    if (length == 0)
        return *this;

    return Math::Vector3D(x / length, y / length, z / length);
}

Math::Vector3D Math::Vector3D::operator-() const
{
    double x = getX();
    double y = getY();
    double z = getZ();
    return Math::Vector3D(-x, -y, -z);
}

Math::Vector3D Math::Vector3D::cross(const Vector3D& other) const {
    return Vector3D(
        getY() * other.getZ() - getZ() * other.getY(),
        getZ() * other.getX() - getX() * other.getZ(),
        getX() * other.getY() - getY() * other.getX() 
    );
}
