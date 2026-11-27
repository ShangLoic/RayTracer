/*
** EPITECH PROJECT, 2025
** B-OOP-400-MAR-4-1-raytracer-taissey.normand-kondo
** File description:
** Matrix
*/

#include "Matrix.hpp"
#include <iostream>

Math::Matrix::Matrix(Vector3D X, Vector3D Y, Vector3D Z)
{
    matrix = {{
        {{X.getX(), X.getY(), X.getZ()}},
        {{Y.getX(), Y.getY(), Y.getZ()}},
        {{Z.getX(), Z.getY(), Z.getZ()}}
    }};
}

Math::Matrix::~Matrix() {}

Math::Matrix Math::Matrix::operator*(const Math::Matrix& other) const
{
    Math::Vector3D Matx(0, 0, 0);
    Math::Vector3D Maty(0, 0, 0);
    Math::Vector3D Matz(0, 0, 0);
    Math::Matrix  result(Matx, Maty, Matz);

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            double sum = 0;
            for (int k = 0; k < 3; ++k) {
                sum += matrix[i][k] * other.getMatrix()[k][j];
            }
            result.changeMatrix()[i][j] = sum;
        }
    }
    return result;
}
