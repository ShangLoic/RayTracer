/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** PrimitiveBuilder
*/

#include "PrimitiveBuilder.hpp"

void Primitive::PrimitiveBuilder::translate(Math::Vector3D vector) {
    _origin.setX(_origin.getX() + vector.getX());
    _origin.setY(_origin.getY() + vector.getY());
    _origin.setZ(_origin.getZ() + vector.getZ());
}

void Primitive::PrimitiveBuilder::rotate(Math::Rotation3D rotation) {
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

void Primitive::PrimitiveBuilder::scale(double scale) {
    setVectorU(_vectorU * scale);
    setVectorV(_vectorV * scale);
    setVectorW(_vectorW * scale);
    setRadius(_radius * scale);
    setHeight(_height * scale);
}

Primitive::PrimitiveBuilder &Primitive::PrimitiveBuilder::setOrigin(Math::Point3D origin) {
    _origin = origin;
    return *this;
}

Primitive::PrimitiveBuilder &Primitive::PrimitiveBuilder::setVectorU(Math::Vector3D vector) {
    _vectorU = vector;
    return *this;
}

Primitive::PrimitiveBuilder &Primitive::PrimitiveBuilder::setVectorV(Math::Vector3D vector) {
    _vectorV = vector;
    return *this;
}

Primitive::PrimitiveBuilder &Primitive::PrimitiveBuilder::setVectorW(Math::Vector3D vector) {
    _vectorW = vector;
    return *this;
}

Primitive::PrimitiveBuilder &Primitive::PrimitiveBuilder::setColor(Color color) {
    _color = color;
    return *this;
}

Primitive::PrimitiveBuilder &Primitive::PrimitiveBuilder::setRadius(double radius) {
    _radius = radius;
    return *this;
}

Primitive::PrimitiveBuilder &Primitive::PrimitiveBuilder::setName(std::string name) {
    _name = name;
    return *this;
}

Primitive::PrimitiveBuilder &Primitive::PrimitiveBuilder::setTransparency(float transparency) {
    _transparency = transparency;
    return *this;
}

Primitive::PrimitiveBuilder &Primitive::PrimitiveBuilder::setHeight(double height) {
    _height = height;
    return *this;
}

Primitive::PrimitiveBuilder &Primitive::PrimitiveBuilder::setvs(Math::Point3D v0, Math::Point3D v1, Math::Point3D v2) {
    _v0 = v0;
    _v1 = v1;
    _v2 = v2;
    return *this;
}

Primitive::PrimitiveBuilder &Primitive::PrimitiveBuilder::setNormal(Math::Vector3D normal) {
    _normal = normal;
    return *this;
}

Primitive::PrimitiveBuilder &Primitive::PrimitiveBuilder::reset() {
    _origin = {};
    _vectorU = {};
    _vectorV = {};
    _vectorW = {};
    _color = {};
    _radius = 0;
    _name = {};
    _transparency = 0;
    _height = 0;

    return *this;
}

std::unique_ptr<Primitive::IPrimitive> Primitive::PrimitiveBuilder::build(std::string str) {
    Factory _factory;
    std::unique_ptr<Primitive::IPrimitive> primitive = _factory.createPrimitive(str);

    primitive->setOrigin(_origin)
    .setVectorU(_vectorU)
    .setVectorV(_vectorV)
    .setVectorW(_vectorW)
    .setColor(_color)
    .setRadius(_radius)
    .setName(_name)
    .setTransparency(_transparency)
    .setHeight(_height)
    .setvs(_v0, _v1, _v2)
    .setNormal(_normal);

    reset();
    return primitive;
}
