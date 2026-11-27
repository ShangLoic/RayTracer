/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Error
*/

#include "Error.hpp"

Utils::Error::Error(ErrorType type) : _type(type)
{
    typeOfError[DIV_ZERO] = "Invalid division";
    typeOfError[UNKNOWN] = "Unknown error";
    typeOfError[INVALID_ARGUMENTS] = "For more informations :\n./raytracer -help";
}

Utils::Error::~Error() {}

const char *Utils::Error::what() const noexcept
{
    return typeOfError.at(_type).c_str();
}