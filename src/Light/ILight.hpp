/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** ILight
*/

#pragma once
#include "../Math/Point3D/Point3D.hpp"
#include "../Math/Color/Color.hpp"
#include "../Primitives/IPrimitive.hpp"
#include <stack>
#include <vector>
#include <memory>
#include "../BVH/BVHNode/BVHNode.hpp"


namespace Light {
    class ILight {
        public:
            virtual ~ILight() = default;

            virtual ILight &setIntensity(float intensity) = 0;
            virtual ILight &setColor(Color color) = 0;
            virtual ILight &setOrigin(Math::Point3D origin) = 0;
            virtual ILight &setVector(Math::Vector3D vector) = 0;

            virtual float getIntensity() const = 0;
            virtual Color getColor() const = 0;
            virtual Math::Point3D getOrigin() const = 0;
            virtual Math::Vector3D getVector() const = 0;
            virtual Color calculateColor(DataHits dataHit, std::unique_ptr<BVHNode> &graph) = 0;
        protected:
        private:
    };
}
