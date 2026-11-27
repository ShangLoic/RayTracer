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
#include <vector>
#include <string>
#include <libconfig.h++>
#include "../Error/Error.hpp"
#include "../../Math/Point3D/Point3D.hpp"
#include "../../Primitives/PrimitiveBuilder/PrimitiveBuilder.hpp"
#include "../../Light/LightBuilder/LightBuilder.hpp"
#include "../../Primitives/IPrimitive.hpp"

namespace Utils {
    class ObjLoader {
        public:
            static std::vector<std::shared_ptr<Primitive::IPrimitive>> load(const std::string& path);
        class ObjError : public std::exception {
            private:
                std::string _message;
            public:
                explicit ObjError(const std::string& message) : _message(message) {}
                ~ObjError() throw() {}
                const char* what() const throw() { return _message.c_str(); }
        };
    };
}