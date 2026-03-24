#include "test.h"

START_TEST(test_floor_positive_scaled_12345_scale_2) {
  s21_decimal input = {{12345, 0, 0, 2 << 16}};
  s21_decimal expected = {{123, 0, 0, 0}};

  s21_decimal result = {0};
  int status = s21_floor(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_floor_positive_max_uint_scaled_0) {
  s21_decimal input = {{MAX_UINT, 0, 0, 0}};
  s21_decimal expected = {{MAX_UINT, 0, 0, 0}};

  s21_decimal result = {0};
  int status = s21_floor(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_floor_large_decimal_binary_test) {
  s21_decimal input = {
      {0b00001111111111111111111111111111, 0b00111110001001010000001001100001,
       0b00100000010011111100111001011110, 0b10000000000010100000000000000000}};

  s21_decimal expected = {{0b10100111011001000000000000000000,
                           0b00001101111000001011011010110011, 0,
                           0b10000000000000000000000000000000}};

  s21_decimal result = {0};
  int status = s21_floor(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_floor_positive_no_fraction) {
  s21_decimal input = {{123, 0, 0, 0}};
  s21_decimal expected = {{123, 0, 0, 0}};

  s21_decimal result = {0};
  int status = s21_floor(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_floor_positive_truncate_fractional_part) {
  s21_decimal input = {{12399, 0, 0, 2 << 16}};
  s21_decimal expected = {{123, 0, 0, 0}};

  s21_decimal result = {0};
  int status = s21_floor(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_floor_negative_fraction_round_down) {
  s21_decimal input = {{12345, 0, 0, (2 << 16) | 1u << 31}};
  s21_decimal expected = {{124, 0, 0, 1u << 31}};

  s21_decimal result = {0};
  int status = s21_floor(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_floor_negative_integer) {
  s21_decimal input = {{2, 0, 0, 1u << 31}};
  s21_decimal expected = {{2, 0, 0, 1u << 31}};

  s21_decimal result = {0};
  int status = s21_floor(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_floor_large_negative_value) {
  s21_decimal input = {{7444923, 0, 0, (5 << 16) | 1u << 31}};
  s21_decimal expected = {{75, 0, 0, 1u << 31}};

  s21_decimal result = {0};
  int status = s21_floor(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_floor_zero_negative) {
  s21_decimal input = {{0, 0, 0, 1u << 31}};
  s21_decimal expected = {{0, 0, 0, 1u << 31}};

  s21_decimal result = {0};
  int status = s21_floor(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_floor_scaled_zero_negative) {
  s21_decimal input = {{0, 0, 0, (27 << 16) | 1u << 31}};
  s21_decimal expected = {{0, 0, 0, 1u << 31}};

  s21_decimal result = {0};
  int status = s21_floor(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_floor_invalid_scale_too_large) {
  s21_decimal input = {{(unsigned)-1, 0, 0, 0x1D0000}};

  s21_decimal result = {0};
  int status = s21_floor(input, &result);

  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(test_floor_max_negative_value) {
  s21_decimal input = {{MAX_UINT, MAX_UINT, MAX_UINT, 1u << 31}};
  s21_decimal expected = {{MAX_UINT, MAX_UINT, MAX_UINT, 1u << 31}};

  s21_decimal result = {0};
  int status = s21_floor(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_floor_large_negative_scaled) {
  s21_decimal input = {{MAX_UINT, MAX_UINT, MAX_UINT, 1 << 16 | 1u << 31}};

  s21_decimal expected = {{0x9999999A, 0x99999999, 0x19999999, 1u << 31}};

  s21_decimal result = {0};
  int status = s21_floor(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_floor_null_pointer) {
  s21_decimal value = {{1234, 0, 0, 0}};
  int code = s21_floor(value, NULL);
  ck_assert_int_eq(code, 1);
}
END_TEST

Suite* floor_suite(void) {
  Suite* s = suite_create("floor");
  TCase* tc = tcase_create("core");

  tcase_add_test(tc, test_floor_positive_scaled_12345_scale_2);
  tcase_add_test(tc, test_floor_positive_max_uint_scaled_0);
  tcase_add_test(tc, test_floor_large_decimal_binary_test);
  tcase_add_test(tc, test_floor_positive_no_fraction);
  tcase_add_test(tc, test_floor_positive_truncate_fractional_part);
  tcase_add_test(tc, test_floor_negative_fraction_round_down);
  tcase_add_test(tc, test_floor_negative_integer);
  tcase_add_test(tc, test_floor_large_negative_value);
  tcase_add_test(tc, test_floor_zero_negative);
  tcase_add_test(tc, test_floor_scaled_zero_negative);
  tcase_add_test(tc, test_floor_invalid_scale_too_large);
  tcase_add_test(tc, test_floor_max_negative_value);
  tcase_add_test(tc, test_floor_large_negative_scaled);
  tcase_add_test(tc, test_floor_null_pointer);

  suite_add_tcase(s, tc);
  return s;
}