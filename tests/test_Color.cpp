#include <criterion/criterion.h>
#include "../src/Math/Color/Color.hpp"
#include <sstream>

Test(Color, constructor_and_getters)
{
    Color c(10.5f, 20.5f, 30.5f);

    cr_assert_float_eq(c.getRed(), 10.5f, 0.001);
    cr_assert_float_eq(c.getGreen(), 20.5f, 0.001);
    cr_assert_float_eq(c.getBlue(), 30.5f, 0.001);
}

Test(Color, clamping_values)
{
    Color c1(-10.0f, 300.0f, 150.0f);

    cr_assert_eq(c1.getRed(), 0.0f);
    cr_assert_eq(c1.getGreen(), 255.0f);
    cr_assert_eq(c1.getBlue(), 150.0f);
}

Test(Color, normalize_unnormalize)
{
    Color c(100.0f, 150.0f, 200.0f);
    Color norm = c.normalize();
    Color unnorm = norm.unnormalize();

    cr_assert_float_eq(norm.getRed(), 100.0f/255.0f, 0.001);
    cr_assert_float_eq(norm.getGreen(), 150.0f/255.0f, 0.001);
    cr_assert_float_eq(norm.getBlue(), 200.0f/255.0f, 0.001);

    cr_assert_float_eq(unnorm.getRed(), 100.0f, 0.1);
    cr_assert_float_eq(unnorm.getGreen(), 150.0f, 0.1);
    cr_assert_float_eq(unnorm.getBlue(), 200.0f, 0.1);
}

Test(Color, addition_operator)
{
    Color c1(100.0f, 150.0f, 200.0f);
    Color c2(50.0f, 60.0f, 70.0f);
    Color result = c1 + c2;

    cr_assert_float_eq(result.getRed(), 150.0f, 0.1);
    cr_assert_float_eq(result.getGreen(), 210.0f, 0.1);
    cr_assert_float_eq(result.getBlue(), 255.0f, 0.1); // Clamped to 255
}

Test(Color, addition_assignment)
{
    Color c1(100.0f, 150.0f, 200.0f);
    Color c2(50.0f, 60.0f, 70.0f);
    c1 += c2;

    cr_assert_float_eq(c1.getRed(), 150.0f, 0.1);
    cr_assert_float_eq(c1.getGreen(), 210.0f, 0.1);
    cr_assert_float_eq(c1.getBlue(), 255.0f, 0.1);
}


Test(Color, multiplication_operator_scalar)
{
    Color c(100.0f, 150.0f, 200.0f);
    Color result = c * 0.5f;

    cr_assert_float_eq(result.getRed(), 50.0f, 0.1);
    cr_assert_float_eq(result.getGreen(), 75.0f, 0.1);
    cr_assert_float_eq(result.getBlue(), 100.0f, 0.1);
}

Test(Color, multiplication_assignment_scalar)
{
    Color c(100.0f, 150.0f, 200.0f);
    c *= 0.5f;

    cr_assert_float_eq(c.getRed(), 50.0f, 0.1);
    cr_assert_float_eq(c.getGreen(), 75.0f, 0.1);
    cr_assert_float_eq(c.getBlue(), 100.0f, 0.1);
}

Test(Color, division_operator)
{
    Color c(100.0f, 150.0f, 200.0f);
    Color result = c / 0.5f;

    cr_assert_float_eq(result.getRed(), 200.0f, 0.1);
    cr_assert_float_eq(result.getGreen(), 255.0f, 0.1);
    cr_assert_float_eq(result.getBlue(), 255.0f, 0.1);
}

Test(Color, division_assignment)
{
    Color c(100.0f, 150.0f, 200.0f);
    c /= 0.5f;

    cr_assert_float_eq(c.getRed(), 200.0f, 0.1);
    cr_assert_float_eq(c.getGreen(), 255.0f, 0.1);
    cr_assert_float_eq(c.getBlue(), 255.0f, 0.1);
}

Test(Color, edge_cases)
{
    Color c1(10.0f, 20.0f, 30.0f);
    Color result = c1 / 0.0001f;
    cr_assert_float_eq(result.getRed(), 255.0f, 0.1);

    Color c2(100.0f, 150.0f, 200.0f);
    Color zero = c2 * 0.0f;
    cr_assert_eq(zero.getRed(), 0.0f);
    cr_assert_eq(zero.getGreen(), 0.0f);
    cr_assert_eq(zero.getBlue(), 0.0f);
}