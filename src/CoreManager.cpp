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

void Core::run()
{
    _scene = factory.createScene("Scene");
    _parser.openfile(_path);
    _scene.get()->setPrimitives(_parser.getPrimitives());
    _scene.get()->setLights(_parser.getLights());
    _scene.get()->setCamera(_parser.getCamera());
    _scene.get()->setMode(_mode);
    _scene.get()->setASA(_asa);
    _scene.get()->run(_path);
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
