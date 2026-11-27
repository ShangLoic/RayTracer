/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Matrix
*/

#pragma once
#include <array>
#include "../Vector3D/Vector3D.hpp" // ou le bon chemin

using Matrix3x3 = std::array<std::array<double, 3>, 3>;

namespace Math {
    class Matrix {
        public:
            Matrix(Vector3D X, Vector3D Y, Vector3D Z);
            ~Matrix();

            Matrix3x3 &changeMatrix() {return matrix;}
            const Matrix3x3 getMatrix() const {return matrix;}
            void setMatrix(int i, int j, int value) {matrix[i][j] = value;}

            Matrix operator*(const Math::Matrix& other) const;
        protected:
        private:
            Matrix3x3 matrix;
    };
}
