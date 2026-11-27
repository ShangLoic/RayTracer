/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** PrimitiveBuilder
*/

#ifndef PRIMITIVEBUILDER_HPP_
#define PRIMITIVEBUILDER_HPP_
#include "../IPrimitive.hpp"
#include "../../Math/Color/Color.hpp"
#include "../../Utils/Enums.hpp"
#include <iostream>
#include <memory>
#include "../../Utils/Factory/Factory.hpp"
#include "../../Math/Matrix/Matrix.hpp"

namespace Primitive {
    class PrimitiveBuilder {
        public:
            PrimitiveBuilder() = default;
            ~PrimitiveBuilder() = default;

            PrimitiveBuilder &setOrigin(Math::Point3D origin);
            PrimitiveBuilder &setVectorU(Math::Vector3D vector);
            PrimitiveBuilder &setVectorV(Math::Vector3D vector);
            PrimitiveBuilder &setVectorW(Math::Vector3D vector);
            PrimitiveBuilder &setColor(Color color);
            PrimitiveBuilder &setRadius(double radius);
            PrimitiveBuilder &setName(std::string name);
            PrimitiveBuilder &setTransparency(float transparency);
            PrimitiveBuilder &setHeight(double height);
            PrimitiveBuilder &setvs(Math::Point3D v0, Math::Point3D v1, Math::Point3D v2);
            PrimitiveBuilder &setNormal(Math::Vector3D normal);
            PrimitiveBuilder &reset();

            void translate(Math::Vector3D vector);
            void rotate(Math::Rotation3D rotation);
            void scale(double scale);

            std::unique_ptr<Primitive::IPrimitive> build(std::string str);
        protected:
        private:
            std::string _name;
            Math::Point3D _origin;      // Bottom left corner for Plane
            Math::Vector3D _vectorU;    // Horizontal
            Math::Vector3D _vectorV;    // Vertical
            Math::Vector3D _vectorW;    // Depth
            double _radius;
            Color _color;
            float _transparency = 0.0;
            double _height;
            Math::Vector3D _normal;
            Math::Point3D _v0, _v1, _v2;
    };
}

#endif /* !PRIMITIVEBUILDER_HPP_ */
