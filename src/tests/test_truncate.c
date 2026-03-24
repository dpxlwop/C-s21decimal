#include "test.h"

START_TEST(test_truncate_zero_macros) {
  s21_decimal input = ZERO_DECIMAL;
  s21_decimal expected = ZERO_DECIMAL;

  s21_decimal result = {0};
  int status = s21_truncate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_truncate_one_macros) {
  s21_decimal input = ONE_DECIMAL;
  s21_decimal expected = ONE_DECIMAL;

  s21_decimal result = {0};
  int status = s21_truncate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_truncate_min_macros) {
  s21_decimal input = MIN_DECIMAL;
  s21_decimal expected = MIN_DECIMAL;

  s21_decimal result = {0};
  int status = s21_truncate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_truncate_max_macros) {
  s21_decimal input = MAX_DECIMAL;
  s21_decimal expected = MAX_DECIMAL;

  s21_decimal result = {0};
  int status = s21_truncate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_truncate_positive_scaled_12345_scale_2) {
  s21_decimal input = {{12345, 0, 0, 2 << 16}};
  s21_decimal expected = {{123, 0, 0, 0}};

  s21_decimal result = {0};
  int status = s21_truncate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_truncate_positive_scaled_12399_scale_2) {
  s21_decimal input = {{12399, 0, 0, 2 << 16}};
  s21_decimal expected = {{123, 0, 0, 0}};

  s21_decimal result = {0};
  int status = s21_truncate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_truncate_negative_scaled_12345_scale_2) {
  s21_decimal input = {{12345, 0, 0, (2 << 16) | (1u << 31)}};
  s21_decimal expected = {{123, 0, 0, (1u << 31)}};

  s21_decimal result = {0};
  int status = s21_truncate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_truncate_zero_scaled) {
  s21_decimal input = {{0, 0, 0, 2 << 16}};
  s21_decimal expected = {{0, 0, 0, 0}};

  s21_decimal result = {0};
  int status = s21_truncate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_truncate_positive_no_fraction) {
  s21_decimal input = {{123, 0, 0, 0}};
  s21_decimal expected = {{123, 0, 0, 0}};

  s21_decimal result = {0};
  int status = s21_truncate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_truncate_small_negative_scaled) {
  s21_decimal input = {{123, 0, 0, (5 << 16) | (1u << 31)}};
  s21_decimal expected = {{0, 0, 0, (1u << 31)}};

  s21_decimal result = {0};
  int status = s21_truncate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_truncate_large_negative_scaled) {
  s21_decimal input = {{MAX_UINT, MAX_UINT, MAX_UINT, (1 << 16) | (1u << 31)}};
  s21_decimal expected = {{0x99999999, 0x99999999, 0x19999999, (1u << 31)}};

  s21_decimal result = {0};
  int status = s21_truncate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_truncate_same_input_output) {
  s21_decimal input = {{123456, 0, 0, 3 << 16}};
  s21_decimal expected = {{123, 0, 0, 0}};

  int status = s21_truncate(input, &input);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&input, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_truncate_invalid_scale_too_large) {
  s21_decimal input = {{(unsigned)-1, 0, 0, 0x1D0000}};

  s21_decimal result = {0};
  int status = s21_truncate(input, &result);

  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(test_truncate_zero_negative) {
  s21_decimal input = {{0, 0, 0, (27 << 16) | (1u << 31)}};
  s21_decimal expected = {{0, 0, 0, (1u << 31)}};

  s21_decimal result = {0};
  int status = s21_truncate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_truncate_max_negative_value) {
  s21_decimal input = {{MAX_UINT, MAX_UINT, MAX_UINT, (1u << 31)}};
  s21_decimal expected = {{MAX_UINT, MAX_UINT, MAX_UINT, (1u << 31)}};

  s21_decimal result = {0};
  int status = s21_truncate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_truncate_simple) {
  s21_decimal input = {{123456, 0, 0, 2 << 16}};
  s21_decimal expected = {{1234, 0, 0, 0}};

  s21_decimal result = {0};
  int status = s21_truncate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_truncate_negative_scaled) {
  s21_decimal input = {{789, 0, 0, (3 << 16) | (1u << 31)}};
  s21_decimal expected = {{0, 0, 0, (1u << 31)}};

  s21_decimal result = {0};
  int status = s21_truncate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_truncate_zero_no_scale) {
  s21_decimal input = {{0, 0, 0, 0}};
  s21_decimal expected = {{0, 0, 0, 0}};

  s21_decimal result = {0};
  int status = s21_truncate(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_truncate_null_pointer) {
  s21_decimal value = {{1234, 0, 0, 0}};
  int code = s21_truncate(value, NULL);
  ck_assert_int_eq(code, 1);
}
END_TEST

Suite* truncate_suite(void) {
  Suite* s = suite_create("truncate");
  TCase* tc = tcase_create("core");

  tcase_add_test(tc, test_truncate_zero_macros);
  tcase_add_test(tc, test_truncate_one_macros);
  tcase_add_test(tc, test_truncate_min_macros);
  tcase_add_test(tc, test_truncate_max_macros);
  tcase_add_test(tc, test_truncate_positive_scaled_12345_scale_2);
  tcase_add_test(tc, test_truncate_positive_scaled_12399_scale_2);
  tcase_add_test(tc, test_truncate_negative_scaled_12345_scale_2);
  tcase_add_test(tc, test_truncate_zero_scaled);
  tcase_add_test(tc, test_truncate_positive_no_fraction);
  tcase_add_test(tc, test_truncate_small_negative_scaled);
  tcase_add_test(tc, test_truncate_large_negative_scaled);
  tcase_add_test(tc, test_truncate_same_input_output);
  tcase_add_test(tc, test_truncate_invalid_scale_too_large);
  tcase_add_test(tc, test_truncate_zero_negative);
  tcase_add_test(tc, test_truncate_max_negative_value);
  tcase_add_test(tc, test_truncate_simple);
  tcase_add_test(tc, test_truncate_negative_scaled);
  tcase_add_test(tc, test_truncate_zero_no_scale);
  tcase_add_test(tc, test_truncate_null_pointer);

  suite_add_tcase(s, tc);
  return s;
}