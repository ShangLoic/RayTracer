/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Color
*/

#pragma once
#include <algorithm>
#include <iostream>

class Color {
    public:
        Color(float red = 0, float green = 0, float blue = 0);
        ~Color();

        float getRed() const;
        void setRed(float value);

        float getGreen() const;
        void setGreen(float value);

        float getBlue() const;
        void setBlue(float value);

        Color normalize() const;
        Color unnormalize() const;

        Color operator+(const Color& color) const;
        Color &operator+=(const Color& color);
        Color operator*(const Color& color) const;
        Color &operator*=(const Color& color);

        Color operator*(float value) const;
        Color &operator*=(float value);
        Color operator/(float value) const;
        Color &operator/=(float value);
    protected:
    private:
        float _red;
        float _green;
        float _blue;
};

std::ostream& operator<<(std::ostream& os, const Color& color);