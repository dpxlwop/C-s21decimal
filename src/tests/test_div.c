#include "test.h"

START_TEST(test_div_NULL) {
  s21_decimal input1 = ZERO_DECIMAL;
  s21_decimal input2 = ZERO_DECIMAL;
  s21_decimal* result = NULL;

  int status = s21_div(input1, input2, result);

  ck_assert_int_eq(status, 1);
}

START_TEST(div_1) {
  s21_decimal value_1 = DECIMAL(10, 0, 0, 0, 0);
  s21_decimal value_2 = ZERO_DECIMAL;
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_div(value_1, value_2, &result);

  ck_assert_int_eq(status, 3); /* divide by zero */
}
END_TEST

START_TEST(div_2) {
  s21_decimal value_1 = DECIMAL(10, 0, 0, 0, 0);
  s21_decimal value_2 = DECIMAL(2, 0, 0, 0, 0);
  s21_decimal expected = DECIMAL(5, 0, 0, 0, 0);
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_div(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(div_3) {
  s21_decimal value_1 = DECIMAL(10, 0, 0, 0, 1);
  s21_decimal value_2 = DECIMAL(2, 0, 0, 0, 0);
  s21_decimal expected = DECIMAL(5, 0, 0, 0, 1);
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_div(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(div_4) {
  s21_decimal value_1 = DECIMAL(2, 0, 0, 0, 0);
  s21_decimal value_2 = DECIMAL(2, 0, 0, 0, 1);
  s21_decimal expected = DECIMAL(1, 0, 0, 0, 1);
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_div(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(div_6) {
  s21_decimal value_1 = DECIMAL(10, 0, 0, 0, 0);
  s21_decimal value_2 = DECIMAL(10, 0, 0, 0, 0);
  s21_decimal expected = DECIMAL(1, 0, 0, 0, 0);
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_div(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(div_7) {
  s21_decimal value_1 = DECIMAL(1, 0, 0, 28, 0);
  s21_decimal value_2 = DECIMAL(1, 0, 0, 28, 0);
  s21_decimal expected = DECIMAL(1, 0, 0, 0, 0);
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_div(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(div_8) {
  s21_decimal value_1 = DECIMAL(15, 0, 0, 0, 1);
  s21_decimal value_2 = ZERO_DECIMAL;
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_div(value_1, value_2, &result);

  ck_assert_int_eq(status, 3); /* divide by zero */
}
END_TEST

START_TEST(div_9) {
  s21_decimal value_1 = DECIMAL(2, 0, 0, 0, 1);
  s21_decimal value_2 = DECIMAL(2, 0, 0, 0, 1);
  s21_decimal expected = DECIMAL(1, 0, 0, 0, 0);
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_div(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(div_10) {
  s21_decimal value_1 = DECIMAL(MAX_UINT, MAX_UINT, MAX_UINT, 28, 0);
  s21_decimal value_2 = DECIMAL(MAX_UINT, MAX_UINT, MAX_UINT, 28, 0);
  s21_decimal expected = DECIMAL(1, 0, 0, 0, 0);
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_div(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(div_11) {
  s21_decimal value_1 = DECIMAL(2, 0, 0, 0, 0);
  s21_decimal value_2 = DECIMAL(0, 0, 0x80000000, 0, 0);
  s21_decimal expected = DECIMAL(0, 0, 0, 0, 0);
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_div(value_1, value_2, &result);

  ck_assert_int_eq(status, 1);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(div_13) {
  s21_decimal value_1 = MAX_DECIMAL;
  s21_decimal value_2 = MAX_DECIMAL;
  s21_decimal expected = DECIMAL(1, 0, 0, 0, 0);
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_div(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(div_14) {
  s21_decimal value_1 = MAX_DECIMAL;
  s21_decimal value_2 = MIN_DECIMAL;
  s21_decimal expected = DECIMAL(1, 0, 0, 0, 1);
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_div(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

Suite* div_suite(void) {
  Suite* s = suite_create("div");
  TCase* tc = tcase_create("core");

  tcase_add_test(tc, test_div_NULL);
  tcase_add_test(tc, div_1);
  tcase_add_test(tc, div_2);
  tcase_add_test(tc, div_3);
  tcase_add_test(tc, div_4);
  tcase_add_test(tc, div_6);
  tcase_add_test(tc, div_7);
  tcase_add_test(tc, div_8);
  tcase_add_test(tc, div_9);
  tcase_add_test(tc, div_10);
  tcase_add_test(tc, div_11);
  tcase_add_test(tc, div_13);
  tcase_add_test(tc, div_14);

  suite_add_tcase(s, tc);
  return s;
}