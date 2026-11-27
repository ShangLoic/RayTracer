/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** IMath
*/

#pragma once
#include <cmath>
#include "../Utils/StandardValue.hpp"

namespace Math {
    class IMath {
        public:
            ~IMath() = default;

            virtual double getX() const = 0;
            virtual void setX(double value) = 0;

            virtual double getY() const = 0;
            virtual void setY(double value) = 0;

            virtual double getZ() const = 0;
            virtual void setZ(double value) = 0;
        protected:
        private:
    };
}