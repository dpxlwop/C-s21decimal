#include "test.h"

START_TEST(test_mul_NULL) {
  s21_decimal input1 = ZERO_DECIMAL;
  s21_decimal input2 = ZERO_DECIMAL;
  s21_decimal* result = NULL;

  int status = s21_mul(input1, input2, result);

  ck_assert_int_eq(status, 1);
}

START_TEST(mul_1) {
  s21_decimal value_1 = DECIMAL(5, 0, 0, 0, 0);
  s21_decimal value_2 = DECIMAL(10, 0, 0, 0, 0);
  s21_decimal expected = DECIMAL(50, 0, 0, 0, 0);
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_mul(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(mul_2) {
  s21_decimal value_1 = DECIMAL(500, 0, 0, 0, 1);
  s21_decimal value_2 = DECIMAL(3, 0, 0, 0, 1);
  s21_decimal expected = DECIMAL(1500, 0, 0, 0, 0);
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_mul(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(mul_4) {
  s21_decimal value_1 = MAX_DECIMAL;
  s21_decimal value_2 = DECIMAL(2, 0, 0, 0, 1);
  s21_set_sign(&value_2, 1);

  s21_decimal result = ZERO_DECIMAL;
  int status = s21_mul(value_1, value_2, &result);

  ck_assert_int_eq(status, 2);  // Overflow
}
END_TEST

START_TEST(mul_5) {
  s21_decimal value_1 = DECIMAL(5, 0, 0, 0, 0);
  s21_decimal value_2 = ZERO_DECIMAL;
  s21_decimal expected = ZERO_DECIMAL;
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_mul(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(mul_6) {
  s21_decimal value_1 = DECIMAL(5, 0, 0, 2, 0);
  s21_decimal value_2 = DECIMAL(10, 0, 0, 3, 0);
  s21_decimal expected = DECIMAL(50, 0, 0, 5, 0);
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_mul(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(mul_7) {
  s21_decimal value_1 = DECIMAL(5, 0, 0, 0, 1);
  s21_decimal value_2 = DECIMAL(10, 0, 0, 0, 0);
  s21_decimal expected = DECIMAL(50, 0, 0, 0, 1);
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_mul(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(mul_8) {
  s21_decimal value_1 = MIN_DECIMAL;
  s21_decimal value_2 = ZERO_DECIMAL;
  s21_decimal expected = ZERO_DECIMAL;
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_mul(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(mul_9) {
  s21_decimal value_1 = DECIMAL(MAX_UINT, MAX_UINT, MAX_UINT, 28, 0);
  s21_decimal value_2 = DECIMAL(0x17FFFFFF, 0x602F7FC3, 0xFCC4D1C3, 28, 0);
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_mul(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
}
END_TEST

START_TEST(mul_10) {
  s21_decimal value_1 = DECIMAL(0x19, 0, 0, 25, 1);
  s21_decimal value_2 = DECIMAL(0x5, 0, 0, 25, 1);
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_mul(value_1, value_2, &result);

  ck_assert_int_eq(status, 2);
}
END_TEST

START_TEST(mul_11) {
  s21_decimal value_1 = DECIMAL(0x55555555, 0, 0x55555555, 0, 0);
  s21_decimal value_2 = DECIMAL(0x55555555, 0x55555555, 0x55555555, 21, 0);
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_mul(value_1, value_2, &result);

  ck_assert_int_eq(status, 1);  // Overflow
}
END_TEST

START_TEST(mul_12) {
  s21_decimal value_1 = DECIMAL(0x55555555, 0, 0x55555555, 0, 1);
  s21_decimal value_2 = DECIMAL(0x55555555, 0, 0, 0, 1);
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_mul(value_1, value_2, &result);

  ck_assert_int_eq(status, 1);  // Overflow
}
END_TEST

Suite* mul_suite(void) {
  Suite* s = suite_create("mul");
  TCase* tc = tcase_create("core");

  tcase_add_test(tc, test_mul_NULL);
  tcase_add_test(tc, mul_1);
  tcase_add_test(tc, mul_2);
  tcase_add_test(tc, mul_4);
  tcase_add_test(tc, mul_5);
  tcase_add_test(tc, mul_6);
  tcase_add_test(tc, mul_7);
  tcase_add_test(tc, mul_8);
  tcase_add_test(tc, mul_9);
  tcase_add_test(tc, mul_10);
  tcase_add_test(tc, mul_11);
  tcase_add_test(tc, mul_12);

  suite_add_tcase(s, tc);
  return s;
}