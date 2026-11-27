/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rotation3D
*/

#pragma once
#include "../AMath.hpp"

namespace Math {
    class Rotation3D : public AMath {
        public:
            Rotation3D() = default;
            Rotation3D(double x, double y, double z);
            ~Rotation3D();

            void setX(double value) override;
            void setY(double value) override;
            void setZ(double value) override;
        protected:
        private:
    };
}
