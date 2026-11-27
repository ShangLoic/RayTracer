/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** APrimitive
*/

#pragma once
#include "IPrimitive.hpp"
#include "../Math/Color/Color.hpp"
#include "../Math/Matrix/Matrix.hpp"
#include <iostream>

namespace Primitive {
    class APrimitive : public IPrimitive {
        public:
            APrimitive() = default;

            void translate(Math::Vector3D vector) override;
            void rotate(Math::Rotation3D rotation) override;
            void scale(double scale) override;
            IPrimitive &setOrigin(Math::Point3D origin) override;
            IPrimitive &setVectorU(Math::Vector3D vector) override;
            IPrimitive &setVectorV(Math::Vector3D vector) override;
            IPrimitive &setVectorW(Math::Vector3D vector) override;
            IPrimitive &setColor(Color color) override;
            IPrimitive &setRadius(double radius) override;
            IPrimitive &setHeight(double height) override;
            IPrimitive &setName(std::string name) override;
            IPrimitive &setTransparency(float transparency) override;
            IPrimitive &setvs(Math::Point3D v0, Math::Point3D v1, Math::Point3D v2) override;
            IPrimitive &setNormal(Math::Vector3D normal) override;

            Math::Point3D getOrigin() const override;
            Math::Vector3D getVectorU() const override;
            Math::Vector3D getVectorV() const override;
            Math::Vector3D getVectorW() const override;
            Color getColor() override;
            double getRadius() const override;
            double getHeight() const override;
            std::string getName() const override;
            float getTransparency() const override;
            Math::Point3D &getv0() override;
            Math::Point3D &getv1() override;
            Math::Point3D &getv2() override;
            Math::Vector3D &getNormal() override;
            BoundingBox getBoundingBox() override;

            bool operator==(std::weak_ptr<Primitive::IPrimitive> prim) override;
        protected:
        private:
            std::string _name;

            Math::Point3D _origin;      // Bottom left corner for Plane
            Math::Vector3D _vectorU;    // Horizontal
            Math::Vector3D _vectorV;    // Vertical
            Math::Vector3D _vectorW;    // Depth
            double _radius;
            double _height;
            Math::Vector3D _normal;
            Math::Point3D _v0, _v1, _v2;

            Color _color;
            float _transparency;
    };
}
