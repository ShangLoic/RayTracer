/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Writer
*/

#include "Writer.hpp"
#include <string>

void Utils::Writer::writeHelp() {
    std::cout << "USAGE: ./raytracer <SCENE_FILE>" << std::endl;
    std::cout << "  SCENE_FILE: scene configuration" << std::endl;
}

void Utils::Writer::writePPMHeader(int width, int height) {
    std::cout << "P3" << std::endl;
    std::cout << width << " " << height << std::endl;
    std::cout << "255" << std::endl;
}

std::string Utils::Writer::writeColor(const Color& color) {
    std::string msg =
        std::to_string(static_cast<int>(color.getRed())) + " " +
        std::to_string(static_cast<int>(color.getGreen())) + " " +
        std::to_string(static_cast<int>(color.getBlue()));

    return msg;
}
