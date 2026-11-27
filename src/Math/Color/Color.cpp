/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Color
*/

#include "Color.hpp"

Color::Color(float red, float green, float blue) {
    setRed(red);
    setGreen(green);
    setBlue(blue);
}

Color::~Color() {}

float Color::getRed() const {
    return _red;
}

void Color::setRed(float value) {
    _red = std::clamp(value, 0.f, 255.f);
}

float Color::getGreen() const {
    return _green;
}

void Color::setGreen(float value) {
    _green = std::clamp(value, 0.f, 255.f);
}

float Color::getBlue() const {
    return _blue;
}

void Color::setBlue(float value) {
    _blue = std::clamp(value, 0.f, 255.f);
}

Color Color::normalize() const {
    return Color(_red / 255.f, _green / 255.f, _blue / 255.f);
}

Color Color::unnormalize() const {
    return Color(_red * 255.f, _green * 255.f, _blue * 255.f);
}

Color Color::operator+(const Color& color) const {
    Color norm1 = this->normalize();
    Color norm2 = color.normalize();

    return Color(
        norm1._red + norm2._red,
        norm1._green + norm2._green,
        norm1._blue + norm2._blue
    ).unnormalize();
}

Color &Color::operator+=(const Color& color) {
    Color result = (*this) + color;

    setRed(result._red);
    setGreen(result._green);
    setBlue(result._blue);
    return *this;
}

Color Color::operator*(const Color& color) const {
    Color norm1 = this->normalize();
    Color norm2 = color.normalize();

    return Color(
        norm1._red * norm2._red,
        norm1._green * norm2._green,
        norm1._blue * norm2._blue
    ).unnormalize();
}

Color &Color::operator*=(const Color& color) {
    Color result = (*this) * color;

    setRed(result._red);
    setGreen(result._green);
    setBlue(result._blue);
    return *this;
}

Color Color::operator*(float value) const {
    value = std::clamp(value, 0.f, 1.f);
    Color result = this->normalize();

    return Color(
        result._red * value,
        result._green * value,
        result._blue * value
    ).unnormalize();
}

Color &Color::operator*=(float value) {
    value = std::clamp(value, 0.f, 1.f);
    Color result = (*this) * value;

    setRed(result._red);
    setGreen(result._green);
    setBlue(result._blue);
    return *this;
}

Color Color::operator/(float value) const {
    value = std::clamp(value, 0.f, 1.f);
    Color result = this->normalize();

    return Color(
        result._red / value,
        result._green / value,
        result._blue / value
    ).unnormalize();
}

Color &Color::operator/=(float value) {
    value = std::clamp(value, 0.f, 1.f);
    Color result = (*this) / value;

    setRed(result._red);
    setGreen(result._green);
    setBlue(result._blue);
    return *this;
}

std::ostream& operator<<(std::ostream& os, const Color& color) {
    os << "Red : " << color.getRed() << std::endl;
    os << "Green : " << color.getGreen() << std::endl;
    os << "Blue : " << color.getBlue() << std::endl;
    return os;
}