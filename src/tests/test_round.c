#include "test.h"

START_TEST(test_round_positive_scaled_12345_scale_2) {
  s21_decimal input = {{12345, 0, 0, 2 << 16}};
  s21_decimal expected = {{123, 0, 0, 0}};

  s21_decimal result = {0};
  int status = s21_round(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_round_negative_scaled_7464923_scale_5) {
  s21_decimal input = {{7464923, 0, 0, (5 << 16) | 1u << 31}};
  s21_decimal expected = {{75, 0, 0, 1u << 31}};

  s21_decimal result = {0};
  int status = s21_round(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_round_positive_max_uint_scaled_0) {
  s21_decimal input = {{MAX_UINT, 0, 0, 0}};
  s21_decimal expected = {{MAX_UINT, 0, 0, 0}};

  s21_decimal result = {0};
  int status = s21_round(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_round_negative_scaled_12345_scale_2) {
  s21_decimal input = {{12345, 0, 0, (2 << 16) | 1u << 31}};
  s21_decimal expected = {{123, 0, 0, 1u << 31}};

  s21_decimal result = {0};
  int status = s21_round(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_round_positive_no_fraction) {
  s21_decimal input = {{123, 0, 0, 0}};
  s21_decimal expected = {{123, 0, 0, 0}};

  s21_decimal result = {0};
  int status = s21_round(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_round_positive_scaled_123456789_scale_8) {
  s21_decimal input = {{123456789, 0, 0, 8 << 16}};
  s21_decimal expected = {{1, 0, 0, 0}};

  s21_decimal result = {0};
  int status = s21_round(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_round_large_decimal_binary_test_1) {
  s21_decimal input = {
      {0b00000000000000000000000000100011, 0b00000000000000000000000000000000,
       0b00000000000000000000000000000000, 0b10000000000000010000000000000000}};

  s21_decimal expected = {
      {0b00000000000000000000000000000100, 0b00000000000000000000000000000000,
       0b00000000000000000000000000000000, 0b10000000000000000000000000000000}};

  s21_decimal result = {0};
  int status = s21_round(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_round_large_decimal_binary_test_2) {
  s21_decimal input = {
      {0b00000000000000000000100110001000, 0b00000000000000000000000000000000,
       0b00000000000000000000000000000000, 0b00000000000000100000000000000000}};

  s21_decimal expected = {
      {0b00000000000000000000000000011000, 0b00000000000000000000000000000000,
       0b00000000000000000000000000000000, 0b00000000000000000000000000000000}};

  s21_decimal result = {0};
  int status = s21_round(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_round_zero_negative) {
  s21_decimal input = {{0, 0, 0, 1u << 31}};
  s21_decimal expected = {{0, 0, 0, 1u << 31}};

  s21_decimal result = {0};
  int status = s21_round(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_round_scaled_zero_negative) {
  s21_decimal input = {{0, 0, 0, (27 << 16) | 1u << 31}};
  s21_decimal expected = {{0, 0, 0, 1u << 31}};

  s21_decimal result = {0};
  int status = s21_round(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_round_invalid_scale_too_large) {
  s21_decimal input = {{(unsigned)-1, 0, 0, 0x1D0000}};

  s21_decimal result = {0};
  int status = s21_round(input, &result);

  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(test_round_max_negative_value) {
  s21_decimal input = {{MAX_UINT, MAX_UINT, MAX_UINT, 1u << 31}};
  s21_decimal expected = {{MAX_UINT, MAX_UINT, MAX_UINT, 1u << 31}};

  s21_decimal result = {0};
  int status = s21_round(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_round_large_negative_scaled) {
  s21_decimal input = {{MAX_UINT, MAX_UINT, MAX_UINT, (1 << 16) | 1u << 31}};

  s21_decimal expected = {{0x9999999A, 0x99999999, 0x19999999, 1u << 31}};

  s21_decimal result = {0};
  int status = s21_round(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_round_simple) {
  s21_decimal input = {{123, 0, 0, 4 << 16}};
  s21_decimal expected = {{0, 0, 0, 0}};

  s21_decimal result = {0};
  int status = s21_round(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_round_down) {
  s21_decimal input = {{123445, 0, 0, 2 << 16}};
  s21_decimal expected = {{1234, 0, 0, 0}};

  s21_decimal result = {0};
  int status = s21_round(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_round_up) {
  s21_decimal input = {{123499, 0, 0, 2 << 16}};
  s21_decimal expected = {{1235, 0, 0, 0}};

  s21_decimal result = {0};
  int status = s21_round(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_round_negative_round_up) {
  s21_decimal input = {{123456, 0, 0, (2 << 16) | 1u << 31}};
  s21_decimal expected = {{1235, 0, 0, 1u << 31}};

  s21_decimal result = {0};
  int status = s21_round(input, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_round_null_pointer) {
  s21_decimal value = {{1234, 0, 0, 0}};
  int code = s21_round(value, NULL);
  ck_assert_int_eq(code, 1);
}
END_TEST

Suite* round_suite(void) {
  Suite* s = suite_create("round");
  TCase* tc = tcase_create("core");

  tcase_add_test(tc, test_round_positive_scaled_12345_scale_2);
  tcase_add_test(tc, test_round_negative_scaled_7464923_scale_5);
  tcase_add_test(tc, test_round_positive_max_uint_scaled_0);
  tcase_add_test(tc, test_round_negative_scaled_12345_scale_2);
  tcase_add_test(tc, test_round_positive_no_fraction);
  tcase_add_test(tc, test_round_positive_scaled_123456789_scale_8);
  tcase_add_test(tc, test_round_large_decimal_binary_test_1);
  tcase_add_test(tc, test_round_large_decimal_binary_test_2);
  tcase_add_test(tc, test_round_zero_negative);
  tcase_add_test(tc, test_round_scaled_zero_negative);
  tcase_add_test(tc, test_round_invalid_scale_too_large);
  tcase_add_test(tc, test_round_max_negative_value);
  tcase_add_test(tc, test_round_large_negative_scaled);
  tcase_add_test(tc, test_round_simple);
  tcase_add_test(tc, test_round_down);
  tcase_add_test(tc, test_round_up);
  tcase_add_test(tc, test_round_negative_round_up);
  tcase_add_test(tc, test_round_null_pointer);

  suite_add_tcase(s, tc);
  return s;
}