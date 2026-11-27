/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Camera
*/

#pragma once

#include <utility>

#include "../Math/Point3D/Point3D.hpp"
#include "Ray.hpp"

namespace RayTracer {
    class Camera {
        public:
            class Screen {
                public:
                    Screen() = default;
                    Screen(Math::Point3D origin, Math::Vector3D vectorU, Math::Vector3D vectorV);
                    ~Screen();

                    void setOrigin(Math::Point3D origin);
                    Math::Point3D getOrigin() const;

                    void setVectorU(Math::Vector3D vector);
                    Math::Vector3D getVectorU() const;

                    void setVectorV(Math::Vector3D vector);
                    Math::Vector3D getVectorV() const;

                    void setVectorW(Math::Vector3D vector);
                    Math::Vector3D getVectorW() const;

                    Math::Point3D pointAt(double u, double v);
                private:
                    Math::Point3D _origin;
                    Math::Vector3D _vectorU;    // Horizontal
                    Math::Vector3D _vectorV;    // Vertical
                    Math::Vector3D _vectorW;    // Depth
            };

            Camera();
            Camera(Math::Point3D origin, std::pair<double, double> resolution, int fieldOfView,
            Math::Vector3D vectorU, Math::Vector3D vectorV, Math::Vector3D vectorW);
            ~Camera();

            void setOrigin(Math::Point3D origin);
            Math::Point3D getOrigin() const;

            void setScreen(Screen screen);
            Screen getScreen() const;

            void setVectorU(Math::Vector3D vector);
            Math::Vector3D getVectorU() const;

            void setVectorV(Math::Vector3D vector);
            Math::Vector3D getVectorV() const;

            void setVectorW(Math::Vector3D vector);
            Math::Vector3D getVectorW() const;

            void setResolution(std::pair<double, double> resolution);
            std::pair<double, double> getResolution() const;

            void setFieldOfView(int fieldOfView);
            int getFieldOfView() const;

            Ray ray(double u, double v);
        protected:
        private:
            Math::Point3D _origin;
            std::pair<double, double> _resolution;
            int _fieldOfView;

            Math::Vector3D _vectorU;    // Horizontal
            Math::Vector3D _vectorV;    // Vertical
            Math::Vector3D _vectorW;    // Depth
            Camera::Screen _screen;
    };
}
