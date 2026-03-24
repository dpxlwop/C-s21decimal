#include <stdio.h>

#include "../internal/decimal_internal.h"
#include "../s21_decimal.h"

int s21_is_less(s21_decimal value1, s21_decimal value2) {
  int res = S21_DECIMAL_COMPARE_TRUE;

  int who_greater = s21_is_less_handle(value1, value2);
  if (who_greater == 1 || who_greater == 0) {
    res = S21_DECIMAL_COMPARE_FALSE;
  }
  return res;
}

int s21_is_less_or_equal(s21_decimal value1, s21_decimal value2) {
  int res = S21_DECIMAL_COMPARE_TRUE;

  int who_greater = s21_is_less_handle(value1, value2);
  if (who_greater == 1) {
    res = S21_DECIMAL_COMPARE_FALSE;
  }
  return res;
}