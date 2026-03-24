#include "test.h"

START_TEST(test_add_NULL) {
  s21_decimal input1 = ZERO_DECIMAL;
  s21_decimal input2 = ZERO_DECIMAL;
  s21_decimal* result = NULL;

  int status = s21_add(input1, input2, result);

  ck_assert_int_eq(status, 1);
}

START_TEST(test_add_zero_macros) {
  s21_decimal input1 = ZERO_DECIMAL;
  s21_decimal input2 = ZERO_DECIMAL;
  s21_decimal expected = ZERO_DECIMAL;

  s21_decimal result = {0};
  int status = s21_add(input1, input2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_add_one_zero_macros) {
  s21_decimal input1 = ONE_DECIMAL;
  s21_decimal input2 = ZERO_DECIMAL;
  s21_decimal expected = ONE_DECIMAL;

  s21_decimal result = {0};
  int status = s21_add(input1, input2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}

START_TEST(test_add_zero_one_macros) {
  s21_decimal input1 = ZERO_DECIMAL;
  s21_decimal input2 = ONE_DECIMAL;
  s21_decimal expected = ONE_DECIMAL;

  s21_decimal result = {0};
  int status = s21_add(input1, input2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}

START_TEST(test_add_one_macros) {
  s21_decimal input1 = ONE_DECIMAL;
  s21_decimal input2 = ONE_DECIMAL;
  s21_decimal expected = {{2, 0, 0, 0}};

  s21_decimal result = {0};
  int status = s21_add(input1, input2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_add_min_max_macros) {
  s21_decimal input1 = MIN_DECIMAL;
  s21_decimal input2 = MAX_DECIMAL;
  s21_decimal expected = {{0, 0, 0, 0}};

  s21_decimal result = {0};
  int status = s21_add(input1, input2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_add_max_min_macros) {
  s21_decimal input1 = MAX_DECIMAL;
  s21_decimal input2 = MIN_DECIMAL;
  s21_decimal expected = {{0, 0, 0, 0}};

  s21_decimal result = {0};
  int status = s21_add(input1, input2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(test_add_one_decimal_negative_macros) {
  s21_decimal input1 = ONE_DECIMAL_NEGATIVE;
  s21_decimal input2 = ONE_DECIMAL;
  s21_decimal expected = {{0, 0, 0, 0}};

  s21_decimal result = {0};
  int status = s21_add(input1, input2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(add_big_mantissas_overflow) {
  s21_decimal val1 = MAX_DECIMAL;
  s21_decimal val2 = ONE_DECIMAL;
  s21_decimal result = ZERO_DECIMAL;

  int code = s21_add(val1, val2, &result);
  ck_assert_int_eq(code, 1);
}
END_TEST

START_TEST(add_trigger_re_rounding) {
  s21_decimal val1 = {{MAX_UINT, MAX_UINT, MAX_UINT, 0}};
  s21_decimal val2 = {{9, 0, 0, 0}};
  s21_set_scale(&val1, 10);
  s21_set_scale(&val2, 10);
  s21_decimal result = {0};
  int code = s21_add(val1, val2, &result);
  ck_assert_int_eq(code, 0);
}
END_TEST

START_TEST(add_opposite_signs_zero_result) {
  s21_decimal val1 = {{100, 0, 0, 0}};
  s21_decimal val2 = {{100, 0, 0, 0}};
  s21_set_sign(&val1, 0);
  s21_set_sign(&val2, 1);

  s21_decimal result = {0};
  int code = s21_add(val1, val2, &result);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(s21_is_zero(result), 1);
  ck_assert_int_eq(s21_get_sign(result), 0);
}
END_TEST

/* tests version 2*/

START_TEST(add_1) {
  s21_decimal value_1 = {{5, 0, 0, 0}};
  s21_decimal value_2 = {{10, 0, 0, 0}};
  s21_decimal expected = {{15, 0, 0, 0}};
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_add(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(add_2) {
  s21_decimal value_1 = ONE_DECIMAL;
  s21_set_scale(&value_1, 28);

  s21_decimal value_2 = ONE_DECIMAL;
  s21_set_scale(&value_2, 28);

  s21_decimal expected = {{2, 0, 0, 0}};
  s21_set_scale(&expected, 28);

  s21_decimal result = ZERO_DECIMAL;
  int status = s21_add(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(add_3) {
  s21_decimal value_1 = {{15, 0, 0, 0}};
  s21_decimal value_2 = {{15, 0, 0, 1u << 31}};

  s21_decimal expected = ZERO_DECIMAL;

  s21_decimal result = ZERO_DECIMAL;
  int status = s21_add(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(add_4) {
  s21_decimal value_1 = MAX_DECIMAL;
  s21_decimal value_2 = {{1, 0, 0, 0}};
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_add(value_1, value_2, &result);

  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(add_5) {
  s21_decimal value_1 = MIN_DECIMAL;
  s21_decimal value_2 = {{4, 0, 0, 1u << 31}};
  s21_decimal result = ZERO_DECIMAL;

  int status = s21_add(value_1, value_2, &result);

  ck_assert_int_eq(status, 2);
}
END_TEST

START_TEST(add_6) {
  s21_decimal value_1 = {{10, 0, 0, 1u << 31}};
  s21_decimal value_2 = {{5, 0, 0, 0}};
  s21_decimal expected = {{5, 0, 0, 1u << 31}};

  s21_decimal result = ZERO_DECIMAL;
  int status = s21_add(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(add_7) {
  s21_decimal value_1 = {{100, 0, 0, 0}};
  s21_set_scale(&value_1, 2);  // 1.00

  s21_decimal value_2 = {{10, 0, 0, 0}};
  s21_set_scale(&value_2, 1);  // 1.0

  s21_decimal expected = {{200, 0, 0, 0x00020000}};  // 2.00

  s21_decimal result = ZERO_DECIMAL;
  int status = s21_add(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(result.bits[0], expected.bits[0]);
  ck_assert_int_eq(result.bits[1], expected.bits[1]);
  ck_assert_int_eq(result.bits[2], expected.bits[2]);
  ck_assert_int_eq(result.bits[3], expected.bits[3]);
}
END_TEST

START_TEST(add_9) {
  s21_decimal value_1 = {{3, 1, 3, 1u << 31}};
  s21_decimal value_2 = {{5, 4, 8, 0}};

  s21_decimal expected = {{2, 3, 5, 0}};

  s21_decimal result = ZERO_DECIMAL;
  int status = s21_add(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(add_10) {
  s21_decimal value_1 = MIN_DECIMAL;
  s21_decimal value_2 = MAX_DECIMAL;

  s21_decimal expected = ZERO_DECIMAL;

  s21_decimal result = ZERO_DECIMAL;
  int status = s21_add(value_1, value_2, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(add_11) {
  s21_decimal value_1 = MAX_DECIMAL;
  s21_decimal value_2 = {{0x9999999A, 0x99999999, 0x19999999, 0x0}};

  s21_decimal result = ZERO_DECIMAL;
  int status = s21_add(value_1, value_2, &result);

  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(add_12) {
  s21_decimal value_1 = MAX_DECIMAL;  // 79228162514264337593543950335
  s21_decimal value_2 = {
      {0x9999999A, 0x99999999, 0x19999999, 1u << 31}};  // отрицательное
  s21_decimal result = {{0, 0, 0, 0}};
  int status = s21_add(value_1, value_2, &result);
  ck_assert_int_eq(status, 0);
}
END_TEST

Suite* add_suite(void) {
  Suite* s = suite_create("add");
  TCase* tc = tcase_create("core");

  tcase_add_test(tc, test_add_NULL);
  tcase_add_test(tc, test_add_zero_macros);
  tcase_add_test(tc, test_add_one_zero_macros);
  tcase_add_test(tc, test_add_zero_one_macros);
  tcase_add_test(tc, test_add_one_macros);
  tcase_add_test(tc, test_add_min_max_macros);
  tcase_add_test(tc, test_add_max_min_macros);
  tcase_add_test(tc, test_add_one_decimal_negative_macros);

  tcase_add_test(tc, add_big_mantissas_overflow);
  tcase_add_test(tc, add_trigger_re_rounding);
  tcase_add_test(tc, add_opposite_signs_zero_result);

  tcase_add_test(tc, add_1);
  tcase_add_test(tc, add_2);
  tcase_add_test(tc, add_3);
  tcase_add_test(tc, add_4);
  tcase_add_test(tc, add_5);
  tcase_add_test(tc, add_6);
  tcase_add_test(tc, add_7);
  tcase_add_test(tc, add_9);
  tcase_add_test(tc, add_10);
  tcase_add_test(tc, add_11);
  tcase_add_test(tc, add_12);

  suite_add_tcase(s, tc);
  return s;
}