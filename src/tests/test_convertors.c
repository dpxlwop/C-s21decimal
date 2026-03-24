#include <check.h>
#include <float.h>  // Для FLT_MAX, FLT_MIN, DBL_EPSILON (хотя для float лучше свой эпсилон)
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#include "../internal/decimal_internal.h"
#include "../s21_decimal.h"

// Макрос для сравнения s21_decimal
// void s21_print_decimal(s21_decimal d) {
//   printf("bits[0]: %u\n", (unsigned int)d.bits[0]);
//   printf("bits[1]: %u\n", (unsigned int)d.bits[1]);
//   printf("bits[2]: %u\n", (unsigned int)d.bits[2]);
//   printf("bits[3]: 0x%08X (Sign: %d, Scale: %d)\n", (unsigned int)d.bits[3],
//          s21_get_sign(d), s21_get_scale(d));
// }

static void s21_null_decimal(s21_decimal* d) {
  d->bits[0] = 0;
  d->bits[1] = 0;
  d->bits[2] = 0;
  d->bits[3] = 0;
}

// --- Тесты для s21_from_int_to_decimal ---
START_TEST(test_from_int_to_decimal_positive) {
  s21_decimal result;
  int src = 12345;
  int error = s21_from_int_to_decimal(src, &result);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 12345);
  ck_assert_int_eq(result.bits[1], 0);
  ck_assert_int_eq(result.bits[2], 0);
  ck_assert_int_eq(s21_get_sign(result), 0);
  ck_assert_int_eq(s21_get_scale(result), 0);
}
END_TEST

START_TEST(test_from_int_to_decimal_negative) {
  s21_decimal result;
  int src = -9876;
  int error = s21_from_int_to_decimal(src, &result);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 9876);
  ck_assert_int_eq(result.bits[1], 0);
  ck_assert_int_eq(result.bits[2], 0);
  ck_assert_int_eq(s21_get_sign(result), 1);
  ck_assert_int_eq(s21_get_scale(result), 0);
}
END_TEST

START_TEST(float_to_decimal_overflow_large) {
  s21_decimal result;
  // переполнение мантиссы при умножении на 10^n
  float input = 8.0e28f;
  int status = s21_from_float_to_decimal(input, &result);
  // ошибка конвертации (слишком большое число)
  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(float_to_decimal_small_scale_with_rounding) {
  s21_decimal result;
  s21_decimal expected = {
      {123457, 0, 0,
       0}};  // 1.234567e-23 -> scale=29, diff=1. 1234567/10=123456 rem 7.
  s21_set_scale(&expected, 28);

  float input = 1.234567e-23f;
  int status = s21_from_float_to_decimal(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(s21_is_equal(result, expected), 1);
}
END_TEST

START_TEST(float_to_decimal_exact_7_digits) {
  s21_decimal result;
  s21_decimal expected;
  float input = 12345.6;
  s21_from_int_to_decimal(123456, &expected);
  s21_set_scale(&expected, 1);

  int status = s21_from_float_to_decimal(input, &result);
  ck_assert_int_eq(status, 0);

  ck_assert_int_eq(s21_is_equal(result, expected), 0);
}
END_TEST

START_TEST(float_to_decimal_min_boundary) {
  s21_decimal result;
  s21_decimal expected = {{1, 0, 0, 0}};
  s21_set_scale(&expected, 28);

  float input = 1e-28f;
  int status = s21_from_float_to_decimal(input, &result);

  ck_assert_int_eq(status, 0);
  // После всех делений и округлений, 1.000000e-28 должно стать 1 с scale=28
  ck_assert_int_eq(s21_is_equal(result, expected), 1);
}
END_TEST

START_TEST(test_from_int_to_decimal_zero) {
  s21_decimal result;
  int src = 0;
  int error = s21_from_int_to_decimal(src, &result);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(result.bits[0], 0);
  ck_assert_int_eq(result.bits[1], 0);
  ck_assert_int_eq(result.bits[2], 0);
  ck_assert_int_eq(s21_get_sign(result), 0);  // Знак 0 по умолчанию 0
  ck_assert_int_eq(s21_get_scale(result), 0);
}
END_TEST

START_TEST(test_from_int_to_decimal_int_max) {
  s21_decimal result;
  int src = INT_MAX;  // 2147483647
  int error = s21_from_int_to_decimal(src, &result);

  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq((unsigned int)result.bits[0], (unsigned int)INT_MAX);
  ck_assert_int_eq(result.bits[1], 0);
  ck_assert_int_eq(result.bits[2], 0);
  ck_assert_int_eq(s21_get_sign(result), 0);
  ck_assert_int_eq(s21_get_scale(result), 0);
}
END_TEST

START_TEST(test_from_int_to_decimal_int_min) {
  s21_decimal result;
  int src = INT_MIN;  // -2147483648
  int error = s21_from_int_to_decimal(src, &result);

  ck_assert_int_eq(error, 0);
  ck_assert_uint_eq((unsigned int)result.bits[0], (unsigned int)INT_MAX + 1U);
  ck_assert_int_eq(result.bits[1], 0);
  ck_assert_int_eq(result.bits[2], 0);
  ck_assert_int_eq(s21_get_sign(result), 1);
  ck_assert_int_eq(s21_get_scale(result), 0);
}
END_TEST

START_TEST(test_from_int_to_decimal_null_dst) {
  int src = 123;
  int error = s21_from_int_to_decimal(src, NULL);
  ck_assert_int_eq(error, 1);  // Ожидаем ошибку
}
END_TEST

// --- Тесты для s21_from_decimal_to_int ---
START_TEST(test_from_decimal_to_int_positive) {
  s21_decimal src;
  s21_null_decimal(&src);
  src.bits[0] = 12345;
  int dst;
  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, 12345);
}
END_TEST

START_TEST(test_from_decimal_to_int_negative) {
  s21_decimal src;
  s21_null_decimal(&src);
  src.bits[0] = 9876;
  s21_set_sign(&src, 1);
  int dst;
  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, -9876);
}
END_TEST

START_TEST(test_from_decimal_to_int_truncate_positive) {
  s21_decimal src;
  s21_null_decimal(&src);
  src.bits[0] = 123456;  // 123.456
  s21_set_scale(&src, 3);
  int dst;
  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, 123);  // Ожидаем усечение
}
END_TEST

START_TEST(test_from_decimal_to_int_truncate_negative) {
  s21_decimal src;
  s21_null_decimal(&src);
  src.bits[0] = 98765;  // -98.765
  s21_set_sign(&src, 1);
  s21_set_scale(&src, 3);
  int dst;
  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, -98);  // Ожидаем усечение
}
END_TEST

START_TEST(test_from_decimal_to_int_zero) {
  s21_decimal src;
  s21_null_decimal(&src);  // Это 0
  int dst;
  int error = s21_from_decimal_to_int(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(dst, 0);
}
END_TEST

START_TEST(test_from_decimal_to_int_overflow_positive) {
  s21_decimal src;
  s21_null_decimal(&src);
  src.bits[0] = INT_MAX;
  src.bits[0]++;  // Сделать чуть больше INT_MAX
  // Если INT_MAX это 0x7FFFFFFF, то src.bits[0] = 0x80000000
  // Это число помещается в unsigned int, но не в int
  int dst;
  int error = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(error, 1);  // Ожидаем ошибку переполнения
}
END_TEST

START_TEST(test_from_decimal_to_int_overflow_negative) {
  s21_decimal src;
  s21_null_decimal(&src);
  src.bits[0] = (unsigned int)INT_MAX + 1U;  // Модуль INT_MIN
  src.bits[0]++;  // чуть больше по модулю, чем INT_MIN
  s21_set_sign(&src, 1);
  int dst;
  int error = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(error, 2);  // Ожидаем ошибку переполнения
}
END_TEST

START_TEST(test_from_decimal_to_int_overflow_large_mantissa_1) {
  s21_decimal src;
  s21_null_decimal(&src);
  src.bits[1] = 1;  // Это число очевидно больше INT_MAX
  int dst;
  int error = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_from_decimal_to_int_overflow_large_mantissa_2) {
  s21_decimal src;
  s21_null_decimal(&src);
  src.bits[2] = 1;  // Это число еще больше
  int dst;
  int error = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_from_decimal_to_int_null_dst) {
  s21_decimal src;
  s21_null_decimal(&src);
  src.bits[0] = 123;
  int error = s21_from_decimal_to_int(src, NULL);
  ck_assert_int_eq(error, 1);
}
END_TEST

// --- Тесты для s21_from_float_to_decimal ---
// Для float тесты сложнее из-за точности.
// Нужно сравнивать результат с ожидаемым s21_decimal.

// Вспомогательная функция для создания s21_decimal для тестов float
s21_decimal create_decimal(unsigned int b0, unsigned int b1, unsigned int b2,
                           int sign, int scale) {
  s21_decimal d;
  s21_null_decimal(&d);
  d.bits[0] = b0;
  d.bits[1] = b1;
  d.bits[2] = b2;
  s21_set_sign(&d, sign);
  s21_set_scale(&d, scale);
  return d;
}

// Вспомогательная функция для сравнения двух s21_decimal
// Возвращает 1 если равны, 0 если нет.
// Для тестов лучше использовать ck_assert_int_eq(s21_is_equal(res, exp), 1);
// Но эта функция может быть полезна для отладки, почему они не равны.
int are_decimals_equal(s21_decimal d1, s21_decimal d2) {
  return d1.bits[0] == d2.bits[0] && d1.bits[1] == d2.bits[1] &&
         d1.bits[2] == d2.bits[2] &&
         d1.bits[3] == d2.bits[3];  // bits[3] включает знак и масштаб
}

START_TEST(test_from_float_to_decimal_simple_negative) {
  s21_decimal result;
  float src = -98.765f;
  s21_decimal expected;
  s21_from_int_to_decimal(98765, &expected);
  s21_set_scale(&expected, 3);
  s21_set_sign(&expected, 1);

  int error = s21_from_float_to_decimal(src, &result);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(s21_is_equal(result, expected), 0);
}
END_TEST

START_TEST(test_from_float_to_decimal_zero) {
  s21_decimal result;
  float src = 0.0f;
  s21_decimal expected = create_decimal(0, 0, 0, 0, 0);
  int error = s21_from_float_to_decimal(src, &result);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(are_decimals_equal(result, expected), 1);
}
END_TEST

START_TEST(test_from_float_to_decimal_neg_zero) {
  s21_decimal result;
  float src = -0.0f;
  s21_decimal expected =
      create_decimal(0, 0, 0, 1, 0);  // Знак должен сохраниться
  int error = s21_from_float_to_decimal(src, &result);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(are_decimals_equal(result, expected), 1);
}
END_TEST

START_TEST(test_from_float_to_decimal_precision_7_digits) {
  s21_decimal result;
  float src = 12345.6f;  // 6 значащих цифр - безопасно для float
  s21_decimal expected;
  s21_from_int_to_decimal(123456, &expected);
  s21_set_scale(&expected, 1);

  int error = s21_from_float_to_decimal(src, &result);

  ck_assert_int_eq(error, 0);
  ck_assert_int_eq(s21_is_equal(result, expected), 0);
}
END_TEST

START_TEST(test_from_float_to_decimal_very_small_error) {
  s21_decimal result;
  float src = 1e-29f;  // Меньше минимально допустимого 1e-28
  // Ожидаем ошибку, result должен быть 0.0 со знаком src
  s21_decimal expected = create_decimal(0, 0, 0, 0, 0);  // src положительный
  int error = s21_from_float_to_decimal(src, &result);

  ck_assert_int_eq(error, 1);
  ck_assert_int_eq(are_decimals_equal(result, expected),
                   1);  // dst должен быть 0
}
END_TEST

START_TEST(test_from_float_to_decimal_very_small_neg_error) {
  s21_decimal result;
  float src = -1e-30f;
  int error = s21_from_float_to_decimal(src, &result);

  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_from_float_to_decimal_too_large_error) {
  s21_decimal result;
  float src = 8e+28f;  // Больше максимального 7.922...e28
  int error = s21_from_float_to_decimal(src, &result);
  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_from_float_to_decimal_nan) {
  s21_decimal result;
  float src = NAN;
  int error = s21_from_float_to_decimal(src, &result);
  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_from_float_to_decimal_inf) {
  s21_decimal result;
  float src = INFINITY;
  int error = s21_from_float_to_decimal(src, &result);
  ck_assert_int_eq(error, 1);
}
END_TEST

START_TEST(test_from_float_to_decimal_null_dst) {
  float src = 123.45f;
  int error = s21_from_float_to_decimal(src, NULL);
  ck_assert_int_eq(error, 1);
}
END_TEST

// --- Тесты для s21_from_decimal_to_float ---
#define FLOAT_EPSILON 1e-6f  // Допустимая погрешность для сравнения float

START_TEST(test_from_decimal_to_float_simple_positive) {
  s21_decimal src = create_decimal(123456, 0, 0, 0, 3);  // 123.456
  float dst;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_lt(fabsf(dst - 123.456f), FLOAT_EPSILON);
}
END_TEST

START_TEST(test_from_decimal_to_float_simple_negative) {
  s21_decimal src = create_decimal(98765, 0, 0, 1, 2);  // -987.65
  float dst;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_lt(fabsf(dst - (-987.65f)), FLOAT_EPSILON);
}
END_TEST

START_TEST(test_from_decimal_to_float_zero) {
  s21_decimal src = create_decimal(0, 0, 0, 0, 0);
  float dst;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, 0.0f);
}
END_TEST

START_TEST(test_from_decimal_to_float_neg_zero) {
  s21_decimal src = create_decimal(0, 0, 0, 1, 0);  // -0
  float dst;
  int error = s21_from_decimal_to_float(src, &dst);

  ck_assert_int_eq(error, 0);
  ck_assert_float_eq(dst, -0.0f);  // Проверка знака нуля
  ck_assert(signbit(dst) != 0);
}
END_TEST

START_TEST(test_from_decimal_to_float_max_scale) {
  s21_decimal src = create_decimal(1, 0, 0, 0, 28);  // 1e-28
  float dst;
  int error = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(error, 0);
  ck_assert_float_lt(fabsf(dst - 1e-28f),
                     1e-28f * FLOAT_EPSILON * 10);  // Относительная погрешность
}
END_TEST

START_TEST(test_from_decimal_to_float_null_dst) {
  s21_decimal src = create_decimal(123, 0, 0, 0, 0);
  int error = s21_from_decimal_to_float(src, NULL);
  ck_assert_int_eq(error, 1);
}
END_TEST

// --- Test Suite Setup ---
Suite* converters_suite(void) {
  Suite* s;
  TCase* tc_core;

  s = suite_create("s21_decimal_converters");
  tc_core = tcase_create("Core");

  // Тесты для s21_from_int_to_decimal
  tcase_add_test(tc_core, test_from_int_to_decimal_positive);
  tcase_add_test(tc_core, test_from_int_to_decimal_negative);
  tcase_add_test(tc_core, test_from_int_to_decimal_zero);
  tcase_add_test(tc_core, test_from_int_to_decimal_int_max);
  tcase_add_test(tc_core, test_from_int_to_decimal_int_min);
  tcase_add_test(tc_core, test_from_int_to_decimal_null_dst);
  tcase_add_test(tc_core, float_to_decimal_overflow_large);
  tcase_add_test(tc_core, float_to_decimal_small_scale_with_rounding);
  tcase_add_test(tc_core, float_to_decimal_exact_7_digits);
  tcase_add_test(tc_core, float_to_decimal_min_boundary);

  // Тесты для s21_from_decimal_to_int
  tcase_add_test(tc_core, test_from_decimal_to_int_positive);
  tcase_add_test(tc_core, test_from_decimal_to_int_negative);
  tcase_add_test(tc_core, test_from_decimal_to_int_truncate_positive);
  tcase_add_test(tc_core, test_from_decimal_to_int_truncate_negative);
  tcase_add_test(tc_core, test_from_decimal_to_int_zero);
  tcase_add_test(tc_core, test_from_decimal_to_int_overflow_positive);
  tcase_add_test(tc_core, test_from_decimal_to_int_overflow_negative);
  tcase_add_test(tc_core, test_from_decimal_to_int_overflow_large_mantissa_1);
  tcase_add_test(tc_core, test_from_decimal_to_int_overflow_large_mantissa_2);
  tcase_add_test(tc_core, test_from_decimal_to_int_null_dst);

  // Тесты для s21_from_float_to_decimal
  tcase_add_test(tc_core, test_from_float_to_decimal_simple_negative);
  tcase_add_test(tc_core, test_from_float_to_decimal_zero);
  tcase_add_test(tc_core, test_from_float_to_decimal_neg_zero);
  tcase_add_test(tc_core, test_from_float_to_decimal_precision_7_digits);
  tcase_add_test(tc_core, test_from_float_to_decimal_very_small_error);
  tcase_add_test(tc_core, test_from_float_to_decimal_very_small_neg_error);
  tcase_add_test(tc_core, test_from_float_to_decimal_too_large_error);
  tcase_add_test(tc_core, test_from_float_to_decimal_nan);
  tcase_add_test(tc_core, test_from_float_to_decimal_inf);
  tcase_add_test(tc_core, test_from_float_to_decimal_null_dst);

  // Тесты для s21_from_decimal_to_float
  tcase_add_test(tc_core, test_from_decimal_to_float_simple_positive);
  tcase_add_test(tc_core, test_from_decimal_to_float_simple_negative);
  tcase_add_test(tc_core, test_from_decimal_to_float_zero);
  tcase_add_test(tc_core, test_from_decimal_to_float_neg_zero);
  tcase_add_test(tc_core, test_from_decimal_to_float_max_scale);
  tcase_add_test(tc_core, test_from_decimal_to_float_null_dst);

  suite_add_tcase(s, tc_core);
  return s;
}
