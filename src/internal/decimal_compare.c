#include <stdint.h>

#include "decimal_internal.h"

static int s21_compare_mantissas(s21_decimal value1, s21_decimal value2);

int s21_is_zero(s21_decimal value) {
  return value.bits[0] == 0 && value.bits[1] == 0 && value.bits[2] == 0;
}

int s21_is_less_handle(s21_decimal value1, s21_decimal value2) {
  int res = 0;

  int value1_sign = s21_get_sign(value1);
  int value2_sign = s21_get_sign(value2);
  if (s21_is_zero(value1) && s21_is_zero(value2)) {
    res = 0;
  } else if (value1_sign != value2_sign) {
    if (value1_sign == POSITIVE) {
      res = 1;
    } else {
      res = 2;
    }
  } else {
    res = s21_compare_same_sign_decimals(value1, value2, value1_sign,
                                         value2_sign);
  }
  return res;
}

int s21_compare_same_sign_decimals(s21_decimal value1, s21_decimal value2,
                                   int value1_sign, int value2_sign) {
  int res = 0;

  s21_decimal val1_norm = value1;
  s21_decimal val2_norm = value2;

  int normalize_result = s21_normalize_decimals(&val1_norm, &val2_norm);
  if (normalize_result == 0) {
    res = s21_compare_mantissas(val1_norm, val2_norm);
  } else {
    int scale1 = s21_get_scale(value1);
    int scale2 = s21_get_scale(value2);

    if (scale1 > scale2) {
      res = 2;
    } else if (scale1 < scale2) {
      res = 1;
    } else {
      res = s21_compare_mantissas(value1, value2);
    }
  }

  if (value1_sign == value2_sign && value1_sign == NEGATIVE && res != 0) {
    if (res == 1) {
      res = 2;
    } else if (res == 2) {
      res = 1;
    }
  }

  return res;
}

static int s21_compare_mantissas(s21_decimal value1, s21_decimal value2) {
  int res = 0;

  if ((uint32_t)value1.bits[2] != (uint32_t)value2.bits[2]) {
    res = ((uint32_t)value1.bits[2] > (uint32_t)value2.bits[2]) ? 1 : 2;
  } else if ((uint32_t)value1.bits[1] != (uint32_t)value2.bits[1]) {
    res = ((uint32_t)value1.bits[1] > (uint32_t)value2.bits[1]) ? 1 : 2;
  } else if ((uint32_t)value1.bits[0] != (uint32_t)value2.bits[0]) {
    res = ((uint32_t)value1.bits[0] > (uint32_t)value2.bits[0]) ? 1 : 2;
  } else {
    res = 0;
  }

  return res;
}