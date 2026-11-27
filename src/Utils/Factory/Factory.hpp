
/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Factory
*/

#pragma once

#include "../../Primitives/IPrimitive.hpp"
#include "../../Light/ILight.hpp"
#include "../../Scene/IScene.hpp"
#include "../Libso/Libso.hpp"
#include "../Error/Error.hpp"

#include <memory>
#include <map>
#include <string>
#include <filesystem>
#include <exception>

class Factory {
    private:
        Utils::Libso _libso;

        std::map<std::string, Primitive::IPrimitive *(*)()> _primitivesCreator;
        std::map<std::string, Light::ILight *(*)()> _lightsCreator;
        std::map<std::string, IScene *(*)()> _scenesCreator;

        void loadPrimitives();
        void loadLights();
        void loadScenes();

    public:
        Factory();
        ~Factory() = default;

        template<typename T>
        std::unique_ptr<T> create(
            const std::string& name,
            const std::map<std::string, T *(*)()>& creatorMap
        ) {
            auto it = creatorMap.find(name);

            if (it == creatorMap.end())
                throw Utils::Error(Utils::ErrorType::UNKNOWN);

            T *rawObject = it->second();

            if (!rawObject)
                throw Utils::Error(Utils::ErrorType::UNKNOWN);

            return std::unique_ptr<T>(rawObject);
        }

        std::unique_ptr<Primitive::IPrimitive> createPrimitive(const std::string& name);

        std::unique_ptr<Light::ILight> createLight(const std::string& name);

        std::unique_ptr<IScene> createScene(const std::string& name);
};
