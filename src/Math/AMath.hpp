/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** AMath
*/

#pragma once
#include "IMath.hpp"

namespace Math {
    class AMath : public IMath{
        public:
            AMath() = default;
            ~AMath();

            double getX() const override;
            void setX(double value) override;

            double getY() const override;
            void setY(double value) override;

            double getZ() const override;
            void setZ(double value) override;

            static double degToRad(double value);
        protected:
        private:
            double _x;
            double _y;
            double _z;
    };
}