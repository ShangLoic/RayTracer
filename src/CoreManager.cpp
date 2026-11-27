/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** CoreManager
*/

#include "CoreManager.hpp"

Core::Core(int ac, std::vector<std::string> av) {
    _mode = PPM;
    _asa = OFF;
    try {
        for (int i = 1; i < ac; i++) {
            if (av[i] == "-help") {
                Utils::Writer::writeHelp();
                return;
            }
            if (av[i] == "-SFML") {
                _mode = SFML;
                continue;
            }
            if (av[i].size() >= 4 && av[i].substr(av[i].size() - 4) == ".cfg" && _path.empty()) {
                _path = av[i];
                continue;
            }
            if (av[i] == "-ASA") {
                _asa = ON;
                continue;
            }
            throw Core::CoreError(Utils::INVALID_ARGUMENTS);
        }
    } catch(Core::CoreError &e) {
        throw Core::CoreError(Utils::INVALID_ARGUMENTS);
    }
}

Core::CoreError::CoreError(Utils::ErrorType type) : Error(type) {}

// void Core::run()
// {
//     _scene = factory.createScene("Scene");
//     _parser.openfile(_path);
//     _scene.get()->setPrimitives(_parser.getPrimitives());
//     _scene.get()->setLights(_parser.getLights());
//     _scene.get()->setCamera(_parser.getCamera());
//     _scene.get()->setMode(_mode);
//     _scene.get()->setASA(_asa);
//     _scene.get()->run(_path);
// }

void Core::run()
{
    std::cerr << "[DEBUG] Core::run entered" << std::endl;

    std::cerr << "[DEBUG] Creating Scene" << std::endl;
    _scene = factory.createScene("Scene");
    std::cerr << "[DEBUG] Scene created successfully" << std::endl;

    std::cerr << "[DEBUG] Opening config: " << _path << std::endl;
    _parser.openfile(_path);
    std::cerr << "[DEBUG] Config opened successfully" << std::endl;

    std::cerr << "[DEBUG] Getting primitives" << std::endl;
    auto primitives = _parser.getPrimitives();
    std::cerr << "[DEBUG] Primitives retrieved: " << primitives.size() << std::endl;

    std::cerr << "[DEBUG] Setting primitives in Scene" << std::endl;
    _scene->setPrimitives(primitives);
    std::cerr << "[DEBUG] Primitives set successfully" << std::endl;

    std::cerr << "[DEBUG] Getting lights" << std::endl;
    auto lights = _parser.getLights();
    std::cerr << "[DEBUG] Lights retrieved: " << lights.size() << std::endl;

    std::cerr << "[DEBUG] Setting lights in Scene" << std::endl;
    _scene->setLights(lights);
    std::cerr << "[DEBUG] Lights set successfully" << std::endl;

    std::cerr << "[DEBUG] Getting camera" << std::endl;
    auto camera = _parser.getCamera();
    std::cerr << "[DEBUG] Camera retrieved" << std::endl;

    std::cerr << "[DEBUG] Setting camera in Scene" << std::endl;
    _scene->setCamera(camera);
    std::cerr << "[DEBUG] Camera set successfully" << std::endl;

    std::cerr << "[DEBUG] Setting mode" << std::endl;
    _scene->setMode(_mode);
    std::cerr << "[DEBUG] Mode set successfully" << std::endl;

    std::cerr << "[DEBUG] Setting ASA" << std::endl;
    _scene->setASA(_asa);
    std::cerr << "[DEBUG] ASA set successfully" << std::endl;

    std::cerr << "[DEBUG] Starting Scene::run" << std::endl;
    _scene->run(_path);
    std::cerr << "[DEBUG] Scene::run completed" << std::endl;
}

void Core::setPath(std::string path) {
    _path = path;
}

std::string Core::getPath() const {
    return _path;
}

void Core::setMode(Mode mode) {
    _mode = mode;
}

Mode Core::getMode() const {
    return _mode;
}
