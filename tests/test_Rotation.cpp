#include <criterion/criterion.h>
#include "../src/Math/Rotation3D/Rotation3D.hpp"
#include <cmath>

Test(Rotation3D, constructor_and_getters) {
    Math::Rotation3D rot(10.5, 20.5, 30.5);

    cr_assert_float_eq(rot.getX(), 10.5, 0.001);
    cr_assert_float_eq(rot.getY(), 20.5, 0.001);
    cr_assert_float_eq(rot.getZ(), 30.5, 0.001);
}

Test(Rotation3D, modulo_360_positive) {
    Math::Rotation3D rot(370.0, 720.5, 1080.0);

    cr_assert_float_eq(rot.getX(), 10.0, 0.001);
    cr_assert_float_eq(rot.getY(), 0.5, 0.001);
    cr_assert_float_eq(rot.getZ(), 0.0, 0.001);
}

