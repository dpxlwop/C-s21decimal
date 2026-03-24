#include "test.h"

START_TEST(test_sub_NULL) {
  s21_decimal input1 = ZERO_DECIMAL;
  s21_decimal input2 = ZERO_DECIMAL;
  s21_decimal* result = NULL;

  int status = s21_sub(input1, input2, result);

  ck_assert_int_eq(status, 1);
}

START_TEST(test_sub_zero_macros) {
  s21_decimal input1 = ZERO_DECIMAL;
  s21_decimal input2 = ZERO_DECIMAL;
  s21_decimal expected = ZERO_DECIMAL;

  s21_decimal result = {0};
  int status = s21_sub(input1, input2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_sub_one_macros) {
  s21_decimal input1 = ONE_DECIMAL;
  s21_decimal input2 = ONE_DECIMAL;
  s21_decimal expected = ZERO_DECIMAL;

  s21_decimal result = {0};
  int status = s21_sub(input1, input2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_sub_min_max_macros) {
  s21_decimal input1 = MIN_DECIMAL;
  s21_decimal input2 = MAX_DECIMAL;
  // s21_decimal expected = {{0, 0, 0, 1u << 31}};

  s21_decimal result = {0};
  int status = s21_sub(input1, input2, &result);

  ck_assert_int_eq(status, 2);  // Overflow
}
END_TEST

START_TEST(test_sub_max_min_macros) {
  s21_decimal input1 = MAX_DECIMAL;
  s21_decimal input2 = MIN_DECIMAL;
  // s21_decimal expected = {{0, 0, 0, 0}};

  s21_decimal result = {0};
  int status = s21_sub(input1, input2, &result);

  ck_assert_int_eq(status, 1);
  // ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_sub_one_decimal_negative_macros) {
  s21_decimal input1 = ONE_DECIMAL_NEGATIVE;
  s21_decimal input2 = ONE_DECIMAL;
  s21_decimal expected = {{2, 0, 0, 1u << 31}};

  s21_decimal result = {0};
  int status = s21_sub(input1, input2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

/* tests version 2*/

START_TEST(sub_1) {
  s21_decimal value_1 = {{5, 0, 0, 0}};
  s21_decimal value_2 = {{10, 0, 0, 0}};
  s21_decimal expected = {{5, 0, 0, 1u << 31}};
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_sub(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(sub_2) {
  s21_decimal value_1 = ONE_DECIMAL;
  s21_set_scale(&value_1, 28);

  s21_decimal value_2 = ONE_DECIMAL;
  s21_set_scale(&value_2, 28);

  s21_decimal expected = ZERO_DECIMAL;
  s21_set_scale(&expected, 28);

  s21_decimal result = ZERO_DECIMAL;
  int status = s21_sub(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(sub_3) {
  s21_decimal value_1 = {{15, 0, 0, 0}};
  s21_decimal value_2 = {{15, 0, 0, 1u << 31}};

  s21_decimal expected = {{30, 0, 0, 0}};

  s21_decimal result = ZERO_DECIMAL;
  int status = s21_sub(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(sub_4) {
  s21_decimal value_1 = MAX_DECIMAL;
  s21_decimal value_2 = {{1, 0, 0, 0}};
  s21_decimal result = ZERO_DECIMAL;
  unsigned int expected = MAX_UINT - 1;
  int status = s21_sub(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq((unsigned int)result.bits[0], expected);
}
END_TEST

START_TEST(sub_5) {
  s21_decimal value_1 = MIN_DECIMAL;
  s21_decimal value_2 = {{4, 0, 0, 0}};
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_sub(value_1, value_2, &result);

  ck_assert_int_eq(status, 2);  // Overflow
}
END_TEST

START_TEST(sub_6) {
  s21_decimal value_1 = {{10, 0, 0, 1u << 31}};
  s21_decimal value_2 = {{5, 0, 0, 0}};
  s21_decimal expected = {{15, 0, 0, 1u << 31}};

  s21_decimal result = ZERO_DECIMAL;
  int status = s21_sub(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(sub_7) {
  s21_decimal value_1 = {{100, 0, 0, 0}};
  s21_set_scale(&value_1, 2);

  s21_decimal value_2 = {{10, 0, 0, 0}};
  s21_set_scale(&value_2, 1);

  s21_decimal expected = {{0, 0, 0, 0}};
  s21_set_scale(&expected, 2);

  s21_decimal result = ZERO_DECIMAL;
  int status = s21_sub(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(sub_9) {
  s21_decimal value_1 = {{3, 1, 3, 1u << 31}};
  s21_decimal value_2 = {{5, 4, 8, 0}};

  s21_decimal expected = {{8, 5, 11, 1u << 31}};

  s21_decimal result = ZERO_DECIMAL;
  int status = s21_sub(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(sub_10) {
  s21_decimal value_1 = MIN_DECIMAL;
  s21_decimal value_2 = MAX_DECIMAL;

  // s21_decimal expected = {{0, 0, 0, 1u << 31}};

  s21_decimal result = ZERO_DECIMAL;
  int status = s21_sub(value_1, value_2, &result);

  ck_assert_int_eq(status, 2);  // Overflow
}
END_TEST

START_TEST(sub_11) {
  s21_decimal value_1 = MAX_DECIMAL;
  s21_decimal value_2 = {{0x9999999A, 0x99999999, 0x19999999, 0x0}};

  s21_decimal result = ZERO_DECIMAL;
  int status = s21_sub(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_int_ne(result.bits[0], 0);
}
END_TEST

Suite* sub_suite(void) {
  Suite* s = suite_create("sub");
  TCase* tc = tcase_create("core");

  tcase_add_test(tc, test_sub_NULL);
  tcase_add_test(tc, test_sub_zero_macros);
  tcase_add_test(tc, test_sub_one_macros);
  tcase_add_test(tc, test_sub_min_max_macros);
  tcase_add_test(tc, test_sub_max_min_macros);
  tcase_add_test(tc, test_sub_one_decimal_negative_macros);

  tcase_add_test(tc, sub_1);
  tcase_add_test(tc, sub_2);
  tcase_add_test(tc, sub_3);
  tcase_add_test(tc, sub_4);
  tcase_add_test(tc, sub_5);
  tcase_add_test(tc, sub_6);
  tcase_add_test(tc, sub_7);
  tcase_add_test(tc, sub_9);
  tcase_add_test(tc, sub_10);
  tcase_add_test(tc, sub_11);

  suite_add_tcase(s, tc);
  return s;
}