/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Writer
*/

#pragma once
#include "../../Math/Vector3D/Vector3D.hpp"
#include "../../RayTracer/Ray.hpp"
#include "../../RayTracer/Camera.hpp"
#include "../StandardValue.hpp"
#include "../../Primitives/IPrimitive.hpp"
#include <iostream>
#include <vector>
#include <memory>

namespace Utils {
    class Writer {
        public:
            static void writeHelp();
            static void writePPMHeader(int width, int height);
            static std::string writeColor(const Color& color);
        protected:
        private:
    };
}
