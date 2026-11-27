/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Core
*/

#include <istream>
#include <queue>
#include <ostream>
#include <fstream>
#include <cstring>
#include <vector>
#include <sstream>
#include <iostream>
#include <memory>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <functional>
#include "Math/Point3D/Point3D.hpp"
#include "RayTracer/Camera.hpp"
#include "Utils/Writer/Writer.hpp"
#include "Utils/StandardValue.hpp"
#include "Utils/Enums.hpp"
#include "Utils/Error/Error.hpp"
#include "Utils/Libso/Libso.hpp"
#include "Utils/Factory/Factory.hpp"
#include "Light/ILight.hpp"
#include "Primitives/IPrimitive.hpp"
#include "Scene/IScene.hpp"
#include "Utils/Parser/Parser.hpp"

using namespace std;

class Core {
    private:
        Factory factory;
        Mode _mode;
        ASA _asa;
        std::string _path;
        Utils::Parser _parser;
        std::unique_ptr<IScene> _scene;
    public:
        class CoreError : public Utils::Error {
            public:
                CoreError(Utils::ErrorType type);
                ~CoreError() = default;
        };

        Core(int ac, std::vector<std::string> av);
        ~Core() = default;

        void run();
        void setPath(std::string path);
        std::string getPath() const;
        void setMode(Mode mode);
        Mode getMode() const;
};
