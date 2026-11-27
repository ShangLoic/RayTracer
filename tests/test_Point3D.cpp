#include <criterion/criterion.h>
#include "../src/Math/Point3D/Point3D.hpp"
#include "../src/Math/Matrix/Matrix.hpp"
#include "../src/Math/Vector3D/Vector3D.hpp"

Test(Point3D, add_vector3d)
{
    Math::Point3D p(1.0, 2.0, 3.0);
    Math::Vector3D v(4.0, 5.0, 6.0);
    auto result = p + v;
    cr_assert_eq(result.getX(), 5.0);
    cr_assert_eq(result.getY(), 7.0);
    cr_assert_eq(result.getZ(), 9.0);
}

Test(Point3D, subtract_vector3d)
{
    Math::Point3D p(4.0, 5.0, 6.0);
    Math::Vector3D v(1.0, 2.0, 3.0);
    auto result = p - v;
    cr_assert_eq(result.getX(), 3.0);
    cr_assert_eq(result.getY(), 3.0);
    cr_assert_eq(result.getZ(), 3.0);
}

Test(Point3D, add_point3d_returns_vector)
{
    Math::Point3D p1(1.0, 1.0, 1.0);
    Math::Point3D p2(2.0, 2.0, 2.0);
    Math::Vector3D v = p1 + p2;
    cr_assert_eq(v.getX(), 3.0);
    cr_assert_eq(v.getY(), 3.0);
    cr_assert_eq(v.getZ(), 3.0);
}

Test(Point3D, subtract_point3d_returns_vector)
{
    Math::Point3D p1(4.0, 4.0, 4.0);
    Math::Point3D p2(1.0, 2.0, 3.0);
    Math::Vector3D v = p1 - p2;
    cr_assert_eq(v.getX(), 3.0);
    cr_assert_eq(v.getY(), 2.0);
    cr_assert_eq(v.getZ(), 1.0);
}

