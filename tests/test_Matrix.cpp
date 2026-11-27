#include <criterion/criterion.h>
#include "../src/Math/Matrix/Matrix.hpp"
#include "../src/Math/Vector3D/Vector3D.hpp"

Test(Matrix, constructor_from_vectors)
{
    Math::Vector3D X(1, 0, 0);
    Math::Vector3D Y(0, 1, 0);
    Math::Vector3D Z(0, 0, 1);
    Math::Matrix mat(X, Y, Z);

    cr_assert_eq(mat.getMatrix()[0][0], 1.0);
    cr_assert_eq(mat.getMatrix()[0][1], 0.0);
    cr_assert_eq(mat.getMatrix()[0][2], 0.0);

    cr_assert_eq(mat.getMatrix()[1][0], 0.0);
    cr_assert_eq(mat.getMatrix()[1][1], 1.0);
    cr_assert_eq(mat.getMatrix()[1][2], 0.0);

    cr_assert_eq(mat.getMatrix()[2][0], 0.0);
    cr_assert_eq(mat.getMatrix()[2][1], 0.0);
    cr_assert_eq(mat.getMatrix()[2][2], 1.0);
}

Test(Matrix, identity_multiplication)
{
    Math::Vector3D X1(1, 0, 0);
    Math::Vector3D Y1(0, 1, 0);
    Math::Vector3D Z1(0, 0, 1);
    Math::Matrix mat1(X1, Y1, Z1);

    Math::Vector3D X2(1, 0, 0);
    Math::Vector3D Y2(0, 1, 0);
    Math::Vector3D Z2(0, 0, 1);
    Math::Matrix mat2(X2, Y2, Z2);

    Math::Matrix result = mat1 * mat2;

    cr_assert_float_eq(result.getMatrix()[0][0], 1.0, 0.001);
    cr_assert_float_eq(result.getMatrix()[1][1], 1.0, 0.001);
    cr_assert_float_eq(result.getMatrix()[2][2], 1.0, 0.001);

    cr_assert_float_eq(result.getMatrix()[0][1], 0.0, 0.001);
    cr_assert_float_eq(result.getMatrix()[1][0], 0.0, 0.001);
}

Test(Matrix, general_multiplication)
{
    Math::Vector3D X1(1, 2, 3);
    Math::Vector3D Y1(4, 5, 6);
    Math::Vector3D Z1(7, 8, 9);
    Math::Matrix mat1(X1, Y1, Z1);

    Math::Vector3D X2(9, 8, 7);
    Math::Vector3D Y2(6, 5, 4);
    Math::Vector3D Z2(3, 2, 1);
    Math::Matrix mat2(X2, Y2, Z2);

    Math::Matrix result = mat1 * mat2;

    cr_assert_float_eq(result.getMatrix()[0][0], 30.0, 0.001);  // 1*9 + 2*6 + 3*3
    cr_assert_float_eq(result.getMatrix()[0][1], 24.0, 0.001);  // 1*8 + 2*5 + 3*2
    cr_assert_float_eq(result.getMatrix()[0][2], 18.0, 0.001);  // 1*7 + 2*4 + 3*1

    cr_assert_float_eq(result.getMatrix()[1][0], 84.0, 0.001);  // 4*9 + 5*6 + 6*3
    cr_assert_float_eq(result.getMatrix()[1][1], 69.0, 0.001);  // 4*8 + 5*5 + 6*2
    cr_assert_float_eq(result.getMatrix()[1][2], 54.0, 0.001);  // 4*7 + 5*4 + 6*1

    cr_assert_float_eq(result.getMatrix()[2][0], 138.0, 0.001); // 7*9 + 8*6 + 9*3
    cr_assert_float_eq(result.getMatrix()[2][1], 114.0, 0.001); // 7*8 + 8*5 + 9*2
    cr_assert_float_eq(result.getMatrix()[2][2], 90.0, 0.001);  // 7*7 + 8*4 + 9*1
}

Test(Matrix, change_matrix_values)
{
    Math::Vector3D X(1, 0, 0);
    Math::Vector3D Y(0, 1, 0);
    Math::Vector3D Z(0, 0, 1);
    Math::Matrix mat(X, Y, Z);

    auto& matrix = mat.changeMatrix();
    matrix[0][0] = 2.0;
    matrix[1][1] = 3.0;
    matrix[2][2] = 4.0;

    cr_assert_eq(mat.getMatrix()[0][0], 2.0);
    cr_assert_eq(mat.getMatrix()[1][1], 3.0);
    cr_assert_eq(mat.getMatrix()[2][2], 4.0);
}