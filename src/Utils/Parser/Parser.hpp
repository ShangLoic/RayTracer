/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Parser
*/

#pragma once
#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <filesystem>
#include <libconfig.h++>
#include "../Error/Error.hpp"
#include "../../Math/Point3D/Point3D.hpp"
#include "../../Math/Color/Color.hpp"
#include "../../RayTracer/Camera.hpp"
#include "../../Primitives/PrimitiveBuilder/PrimitiveBuilder.hpp"
#include "../../Light/LightBuilder/LightBuilder.hpp"
#include "../../Primitives/IPrimitive.hpp"
#include "../ObjLoader/ObjLoader.hpp"

namespace Utils {
    class Parser {
        private:
            std::vector<std::shared_ptr<Primitive::IPrimitive>> _primitives;
            std::vector<std::shared_ptr<Light::ILight>> _lights;
            RayTracer::Camera _camera;
            std::vector<std::shared_ptr<Primitive::IPrimitive>> _objects;

            std::filesystem::path _currentConfigPath;
            std::filesystem::path resolvePath(const std::string &path);
        public:
            class ErrorParser : public Error {
                public:
                    ErrorParser(ErrorType type);
                    ~ErrorParser();
            };
            void openfile(std::string fileName);
            void fillCamera(libconfig::Config *cfg);
            void initPrimitives(libconfig::Config *cfg);
            void fillSphere(libconfig::Setting &spheres);
            void initLights(libconfig::Config *cfg);
            void fillLights(libconfig::Setting &lights, std::string type);
            void fillPlane(libconfig::Setting &planes, std::string type);
            void fillConeOrCylinder(libconfig::Setting &cones, std::string type);
            void fillTriangle(libconfig::Setting &cones);
            void initobj(libconfig::Config *cfg);
            void fillObj(libconfig::Setting &objects);
            void initOtherScene(libconfig::Config *cfg);
            void fillOtherScene(libconfig::Setting &scenes);
            Math::Point3D fillOrigin(const libconfig::Setting &setting);
            Color fillColor(const libconfig::Setting &setting);
            Math::Vector3D fillVector(const libconfig::Setting &setting, const char* name, const char* point);
            Math::Point3D fillOriginTriangle(const libconfig::Setting &setting, const char* name, const char* point);
            RayTracer::Camera getCamera();
            std::vector<std::shared_ptr<Primitive::IPrimitive>> getPrimitives();
            std::vector<std::shared_ptr<Light::ILight>> getLights();
        protected:
    };
}