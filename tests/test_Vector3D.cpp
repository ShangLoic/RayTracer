#include <criterion/criterion.h>
#include "../src/Math/Vector3D/Vector3D.hpp"
#include "../src/Math/Matrix/Matrix.hpp"
#include <cmath>

Test(Vector3D, constructor_and_basic_operations) {
    Math::Vector3D v(1.0, 2.0, 3.0);

    cr_assert_float_eq(v.getX(), 1.0, 0.001);
    cr_assert_float_eq(v.getY(), 2.0, 0.001);
    cr_assert_float_eq(v.getZ(), 3.0, 0.001);
}

Test(Vector3D, length_calculation) {
    Math::Vector3D v(1.0, 2.0, 2.0);
    double len = v.length();

    cr_assert_float_eq(len, 3.0, 0.001);
}

Test(Vector3D, addition_operations) {
    Math::Vector3D v1(1.0, 2.0, 3.0);
    Math::Vector3D v2(4.0, 5.0, 6.0);

    Math::Vector3D add = v1 + v2;
    cr_assert_float_eq(add.getX(), 5.0, 0.001);
    cr_assert_float_eq(add.getY(), 7.0, 0.001);
    cr_assert_float_eq(add.getZ(), 9.0, 0.001);

    v1 += v2;
    cr_assert_float_eq(v1.getX(), 5.0, 0.001);
    cr_assert_float_eq(v1.getY(), 7.0, 0.001);
    cr_assert_float_eq(v1.getZ(), 9.0, 0.001);
}

Test(Vector3D, subtraction_operations) {
    Math::Vector3D v1(4.0, 5.0, 6.0);
    Math::Vector3D v2(1.0, 2.0, 3.0);

    Math::Vector3D sub = v1 - v2;
    cr_assert_float_eq(sub.getX(), 3.0, 0.001);
    cr_assert_float_eq(sub.getY(), 3.0, 0.001);
    cr_assert_float_eq(sub.getZ(), 3.0, 0.001);

    v1 -= v2;
    cr_assert_float_eq(v1.getX(), 3.0, 0.001);
    cr_assert_float_eq(v1.getY(), 3.0, 0.001);
    cr_assert_float_eq(v1.getZ(), 3.0, 0.001);
}

Test(Vector3D, componentwise_multiplication) {
    Math::Vector3D v1(1.0, 2.0, 3.0);
    Math::Vector3D v2(4.0, 5.0, 6.0);

    Math::Vector3D mul = v1 * v2;
    cr_assert_float_eq(mul.getX(), 4.0, 0.001);
    cr_assert_float_eq(mul.getY(), 10.0, 0.001);
    cr_assert_float_eq(mul.getZ(), 18.0, 0.001);

    v1 *= v2;
    cr_assert_float_eq(v1.getX(), 4.0, 0.001);
    cr_assert_float_eq(v1.getY(), 10.0, 0.001);
    cr_assert_float_eq(v1.getZ(), 18.0, 0.001);
}

Test(Vector3D, scalar_operations) {
    Math::Vector3D v(1.0, 2.0, 3.0);
    double scalar = 2.0;

    Math::Vector3D mul = v * scalar;
    cr_assert_float_eq(mul.getX(), 2.0, 0.001);
    cr_assert_float_eq(mul.getY(), 4.0, 0.001);
    cr_assert_float_eq(mul.getZ(), 6.0, 0.001);

    v *= scalar;
    cr_assert_float_eq(v.getX(), 2.0, 0.001);
    cr_assert_float_eq(v.getY(), 4.0, 0.001);
    cr_assert_float_eq(v.getZ(), 6.0, 0.001);

    Math::Vector3D div = v / scalar;
    cr_assert_float_eq(div.getX(), 1.0, 0.001);
    cr_assert_float_eq(div.getY(), 2.0, 0.001);
    cr_assert_float_eq(div.getZ(), 3.0, 0.001);
}

Test(Vector3D, dot_product) {
    Math::Vector3D v1(1.0, 2.0, 3.0);
    Math::Vector3D v2(4.0, 5.0, 6.0);
    double dot = v1.dot(v2);

    cr_assert_float_eq(dot, 32.0, 0.001);
}

Test(Vector3D, cross_product) {
    Math::Vector3D v1(1.0, 0.0, 0.0);
    Math::Vector3D v2(0.0, 1.0, 0.0);
    Math::Vector3D cross = v1.cross(v2);

    cr_assert_float_eq(cross.getX(), 0.0, 0.001);
    cr_assert_float_eq(cross.getY(), 0.0, 0.001);
    cr_assert_float_eq(cross.getZ(), 1.0, 0.001);
}

Test(Vector3D, normalization) {
    Math::Vector3D v(3.0, 0.0, 4.0);
    Math::Vector3D norm = v.normalize();

    double len = norm.length();
    cr_assert_float_eq(len, 1.0, 0.001);
    cr_assert_float_eq(norm.getX(), 0.6, 0.001);
    cr_assert_float_eq(norm.getY(), 0.0, 0.001);
    cr_assert_float_eq(norm.getZ(), 0.8, 0.001);
}

Test(Vector3D, matrix_multiplication) {
    Math::Matrix m({
        {1.0, 0.0, 0.0},
        {0.0, 2.0, 0.0},
        {0.0, 0.0, 3.0}
    });
    Math::Vector3D v(1.0, 1.0, 1.0);
    Math::Vector3D res = v * m;

    cr_assert_float_eq(res.getX(), 1.0, 0.001);
    cr_assert_float_eq(res.getY(), 2.0, 0.001);
    cr_assert_float_eq(res.getZ(), 3.0, 0.001);
}

Test(Vector3D, unary_minus) {
    Math::Vector3D v(1.0, -2.0, 3.0);
    Math::Vector3D neg = -v;

    cr_assert_float_eq(neg.getX(), -1.0, 0.001);
    cr_assert_float_eq(neg.getY(), 2.0, 0.001);
    cr_assert_float_eq(neg.getZ(), -3.0, 0.001);
}

Test(Vector3D, zero_vector_operations) {
    Math::Vector3D zero(0.0, 0.0, 0.0);
    Math::Vector3D v(1.0, 2.0, 3.0);

    Math::Vector3D norm = zero.normalize();
    cr_assert_float_eq(norm.getX(), 0.0, 0.001);
    cr_assert_float_eq(norm.getY(), 0.0, 0.001);
    cr_assert_float_eq(norm.getZ(), 0.0, 0.001);

    Math::Vector3D div = v / 0.0;
    cr_assert(std::isinf(div.getX()) || std::isnan(div.getX()));
    cr_assert(std::isinf(div.getY()) || std::isnan(div.getY()));
    cr_assert(std::isinf(div.getZ()) || std::isnan(div.getZ()));
}