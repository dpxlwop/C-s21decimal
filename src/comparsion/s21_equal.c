#include "../internal/decimal_internal.h"
#include "../s21_decimal.h"

int s21_is_equal(s21_decimal value1, s21_decimal value2) {
  int res = S21_DECIMAL_COMPARE_TRUE;

  int value1_sign = s21_get_sign(value1);  // знаки тут
  int value2_sign = s21_get_sign(value2);

  s21_decimal norm_val1 = value1;  // тут копия для нормализации
  s21_decimal norm_val2 = value2;

  if (s21_is_zero(value1) && s21_is_zero(value2)) {
    res = S21_DECIMAL_COMPARE_TRUE;
  } else if (value1_sign != value2_sign) {
    res = S21_DECIMAL_COMPARE_FALSE;
  } else if (s21_normalize_decimals(&norm_val1, &norm_val2) == 0) {
    res = (norm_val1.bits[0] == norm_val2.bits[0] &&
           norm_val1.bits[1] == norm_val2.bits[1] &&
           norm_val1.bits[2] == norm_val2.bits[2])
              ? S21_DECIMAL_COMPARE_TRUE
              : S21_DECIMAL_COMPARE_FALSE;
  } else {
    int scale1 = s21_get_scale(value1);
    int scale2 = s21_get_scale(value2);

    if (scale1 == scale2) {
      res =
          (value1.bits[0] == value2.bits[0] &&
           value1.bits[1] == value2.bits[1] && value1.bits[2] == value2.bits[2])
              ? S21_DECIMAL_COMPARE_TRUE
              : S21_DECIMAL_COMPARE_FALSE;
    } else {
      res = S21_DECIMAL_COMPARE_FALSE;
    }
  }
  return res;
}

int s21_is_not_equal(s21_decimal value1, s21_decimal value2) {
  return !s21_is_equal(value1, value2);
}
