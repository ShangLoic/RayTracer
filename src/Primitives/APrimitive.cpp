/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** APrimitive
*/

#include "APrimitive.hpp"

void Primitive::APrimitive::translate(Math::Vector3D vector) {
    _origin.setX(_origin.getX() + vector.getX());
    _origin.setY(_origin.getY() + vector.getY());
    _origin.setZ(_origin.getZ() + vector.getZ());
}

void Primitive::APrimitive::rotate(Math::Rotation3D rotation) {
    rotation.setX(Math::AMath::degToRad(rotation.getX()));
    rotation.setY(Math::AMath::degToRad(rotation.getY()));
    rotation.setZ(Math::AMath::degToRad(rotation.getZ()));

    Math::Vector3D MRXx(1, 0, 0);
    Math::Vector3D MRXy(0, cos(rotation.getX()), -sin(rotation.getX()));
    Math::Vector3D MRXz(0, sin(rotation.getX()), cos(rotation.getX()));
    Math::Vector3D MRYx(cos(rotation.getY()), 0, sin(rotation.getY()));
    Math::Vector3D MRYy(0, 1, 0);
    Math::Vector3D MRYz(-sin(rotation.getY()), 0, cos(rotation.getY()));
    Math::Vector3D MRZx(cos(rotation.getZ()), -sin(rotation.getZ()), 0);
    Math::Vector3D MRZy(sin(rotation.getZ()), cos(rotation.getZ()), 0);
    Math::Vector3D MRZz(0, 0, 1);
    Math::Matrix MRX(MRXx, MRXy, MRXz);
    Math::Matrix MRY(MRYx, MRYy, MRYz);
    Math::Matrix MRZ(MRZx, MRZy, MRZz);
    Math::Matrix MR = MRZ * MRY * MRX;

    _vectorU *= MR;
    _vectorV *= MR;
    _vectorW *= MR;
}

void Primitive::APrimitive::scale(double scale) {
    setVectorU(getVectorU() * scale);
    setVectorV(getVectorV() * scale);
    setVectorW(getVectorW() * scale);
    setRadius(getRadius() * scale);
    setHeight(getHeight() * scale);
}

Primitive::IPrimitive &Primitive::APrimitive::setOrigin(Math::Point3D origin) {
    _origin = origin;
    return *this;
}

Math::Point3D Primitive::APrimitive::getOrigin() const {
    return _origin;
}

Math::Vector3D Primitive::APrimitive::getVectorU() const
{
    return _vectorU;
}

Primitive::IPrimitive &Primitive::APrimitive::setVectorU(Math::Vector3D vectorU)
{
    _vectorU = vectorU;
    return *this;
}

Math::Vector3D Primitive::APrimitive::getVectorV() const
{
    return _vectorV;
}

Primitive::IPrimitive &Primitive::APrimitive::setVectorV(Math::Vector3D vectorV)
{
    _vectorV = vectorV;
    return *this;
}

Math::Vector3D Primitive::APrimitive::getVectorW() const
{
    return _vectorW;
}

Primitive::IPrimitive &Primitive::APrimitive::setVectorW(Math::Vector3D vectorW)
{
    _vectorW = vectorW;
    return *this;
}

Primitive::IPrimitive &Primitive::APrimitive::setColor(Color color)
{
    _color = color;
    return *this;
}

Color Primitive::APrimitive::getColor()
{
    return _color;
}

Primitive::IPrimitive &Primitive::APrimitive::setRadius(double radius) {
    _radius = radius;
    return *this;
}

double Primitive::APrimitive::getRadius() const
{
    return _radius;
}

Primitive::IPrimitive &Primitive::APrimitive::setHeight(double height) {
    _height = height;
    return *this;
}

double Primitive::APrimitive::getHeight() const
{
    return _height;
}

Primitive::IPrimitive &Primitive::APrimitive::setName(std::string name) {
    _name = name;
    return *this;
}

std::string Primitive::APrimitive::getName() const {
    return _name;
}

Primitive::IPrimitive &Primitive::APrimitive::setTransparency(float transparency) {
    _transparency = transparency;
    return *this;
}

float Primitive::APrimitive::getTransparency() const {
    return _transparency;
}

Primitive::IPrimitive &Primitive::APrimitive::setvs(Math::Point3D v0, Math::Point3D v1, Math::Point3D v2) {
    _v0 = v0;
    _v1 = v1;
    _v2 = v2;
    return *this;
}

Primitive::IPrimitive &Primitive::APrimitive::setNormal(Math::Vector3D normal) {
    _normal = normal;
    return *this;
}

Math::Point3D &Primitive::APrimitive::getv0() {
    return _v0;
}

Math::Point3D &Primitive::APrimitive::getv1() {
    return _v1;
}

Math::Point3D &Primitive::APrimitive::getv2() {
    return _v2;
}

Math::Vector3D &Primitive::APrimitive::getNormal() {
    return _normal;
}

BoundingBox Primitive::APrimitive::getBoundingBox() {
    return BoundingBox();
}

bool Primitive::APrimitive::operator==(std::weak_ptr<Primitive::IPrimitive> prim)
{
    return this->getOrigin() == prim.lock()->getOrigin();
}