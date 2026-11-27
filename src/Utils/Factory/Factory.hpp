/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Factory
*/

#pragma once

#include "../../Primitives/IPrimitive.hpp"
#include "../../Light/ILight.hpp"
#include "../../Scene/Scene.hpp"
#include "../Libso/Libso.hpp"
#include "../Error/Error.hpp"
#include <memory>
#include <map>
#include <functional>
#include <string>
#include <stdlib.h>
#include <filesystem>
#include <string>
#include <exception>

class Factory {
    private:
        Utils::Libso _libso;

        std::map<std::string, std::unique_ptr<Primitive::IPrimitive>(*)()> _primitivesCreator;
        std::map<std::string, std::unique_ptr<Light::ILight>(*)()> _lightsCreator;
        std::map<std::string, std::unique_ptr<IScene>(*)()> _scenesCreator;

        void loadPrimitives();
        void loadLights();
        void loadScenes();

    public:
        Factory();
        ~Factory() = default;

        template<typename T>
        std::unique_ptr<T> create(const std::string& name, std::map<std::string, std::unique_ptr<T>(*)()> creatorMap) {
            auto it = creatorMap.find(name);
            if (it != creatorMap.end())
                return it->second();
            throw Utils::Error(Utils::ErrorType::UNKNOWN);
        }

        std::unique_ptr<Primitive::IPrimitive> createPrimitive(const std::string& name);

        std::unique_ptr<Light::ILight> createLight(const std::string& name);

        std::unique_ptr<IScene> createScene(const std::string& name);
};