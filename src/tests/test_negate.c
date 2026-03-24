#include "test.h"

START_TEST(test_negate_zero_macros) {
  s21_decimal input = ZERO_DECIMAL;
  s21_decimal expected = ZERO_DECIMAL_NEGATIVE;

  s21_decimal result = {0};
  int status = s21_negate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_negate_one_macros) {
  s21_decimal input = ONE_DECIMAL;
  s21_decimal expected = ONE_DECIMAL_NEGATIVE;

  s21_decimal result = {0};
  int status = s21_negate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_negate_min_macros) {
  s21_decimal input = MIN_DECIMAL;
  s21_decimal expected = MAX_DECIMAL;

  s21_decimal result = {0};
  int status = s21_negate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_negate_max_macros) {
  s21_decimal input = MAX_DECIMAL;
  s21_decimal expected = MIN_DECIMAL;

  s21_decimal result = {0};
  int status = s21_negate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_negate_positive_zero) {
  s21_decimal input = ZERO_DECIMAL;
  s21_decimal expected = ZERO_DECIMAL_NEGATIVE;

  s21_decimal result = {0};
  int status = s21_negate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_negate_negative_zero) {
  s21_decimal input = ZERO_DECIMAL_NEGATIVE;
  s21_decimal expected = ZERO_DECIMAL;

  s21_decimal result = {0};
  int status = s21_negate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_negate_positive_one) {
  s21_decimal input = ONE_DECIMAL;
  s21_decimal expected = ONE_DECIMAL_NEGATIVE;

  s21_decimal result = {0};
  int status = s21_negate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_negate_negative_one) {
  s21_decimal input = ONE_DECIMAL_NEGATIVE;
  s21_decimal expected = ONE_DECIMAL;

  s21_decimal result = {0};
  int status = s21_negate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_negate_positive_value) {
  s21_decimal input = {{456, 0, 0, 0}};
  s21_decimal expected = {{456, 0, 0, 1u << 31}};

  s21_decimal result = {0};
  int status = s21_negate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_negate_negative_value) {
  s21_decimal input = {{123456, 0, 0, 1u << 31}};
  s21_decimal expected = {{123456, 0, 0, 0}};

  s21_decimal result = {0};
  int status = s21_negate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_negate_max_uint) {
  s21_decimal input = {{MAX_UINT, 0, 0, 0}};
  s21_decimal expected = {{MAX_UINT, 0, 0, 1u << 31}};

  s21_decimal result = {0};
  int status = s21_negate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_negate_large_value) {
  s21_decimal input = {{1, 1, 1, 0}};
  s21_decimal expected = {{1, 1, 1, 1u << 31}};

  s21_decimal result = {0};
  int status = s21_negate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_negate_scaled_value) {
  s21_decimal input = {{123456, 0, 0, 5 << 16}};
  s21_decimal expected = {{123456, 0, 0, (5 << 16) | (1u << 31)}};

  s21_decimal result = {0};
  int status = s21_negate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_negate_invalid_scale) {
  s21_decimal input = {{0, 0, 0, 0x1D0000}};

  s21_decimal result = {0};
  int status = s21_negate(input, &result);

  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(test_negate_max_decimal) {
  s21_decimal input = MAX_DECIMAL;
  s21_decimal expected = MIN_DECIMAL;

  s21_decimal result = {0};
  int status = s21_negate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_negate_min_decimal) {
  s21_decimal input = MIN_DECIMAL;
  s21_decimal expected = MAX_DECIMAL;

  s21_decimal result = {0};
  int status = s21_negate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_negate_null_pointer) {
  s21_decimal value = {{1234, 0, 0, 0}};
  int code = s21_negate(value, NULL);
  ck_assert_int_eq(code, 1);
}
END_TEST

Suite* negate_suite(void) {
  Suite* s = suite_create("negate");
  TCase* tc = tcase_create("core");

  tcase_add_test(tc, test_negate_zero_macros);
  tcase_add_test(tc, test_negate_one_macros);
  tcase_add_test(tc, test_negate_min_macros);
  tcase_add_test(tc, test_negate_max_macros);
  tcase_add_test(tc, test_negate_null_pointer);
  tcase_add_test(tc, test_negate_positive_zero);
  tcase_add_test(tc, test_negate_negative_zero);
  tcase_add_test(tc, test_negate_positive_one);
  tcase_add_test(tc, test_negate_negative_one);
  tcase_add_test(tc, test_negate_positive_value);
  tcase_add_test(tc, test_negate_negative_value);
  tcase_add_test(tc, test_negate_max_uint);
  tcase_add_test(tc, test_negate_large_value);
  tcase_add_test(tc, test_negate_scaled_value);
  tcase_add_test(tc, test_negate_invalid_scale);
  tcase_add_test(tc, test_negate_max_decimal);
  tcase_add_test(tc, test_negate_min_decimal);

  suite_add_tcase(s, tc);
  return s;
}