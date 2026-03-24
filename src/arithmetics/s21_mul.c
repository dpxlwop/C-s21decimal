#include <stdint.h>
#include <stdlib.h>

#include "../big_decimal/big_decimal.h"
#include "../internal/decimal_internal.h"
#include "../s21_decimal.h"

int s21_mul(s21_decimal value1, s21_decimal value2, s21_decimal* result) {
  int status_code = S21_DECIMAL_OK;
  if (result == NULL) return S21_DECIMAL_TOO_LARGE;

  s21_clear_decimal(result);

  int result_scale = s21_get_scale(value1) + s21_get_scale(value2);

  int result_sign = s21_get_sign(value1) != s21_get_sign(value2);

  big_decimal value1_big = {{0}}, value2_big = {{0}};
  from_decimal_to_big(value1, &value1_big);
  from_decimal_to_big(value2, &value2_big);

  big_decimal big_result = {{0}};
  status_code = big_decimal_mul(&value1_big, &value2_big, &big_result);

  if (status_code == S21_DECIMAL_OK) {
    status_code =
        big_decimal_normalize(&big_result, &result_scale, result_sign);
  }

  if (status_code == S21_DECIMAL_OK) {
    from_big_to_decimal(&big_result, result);

    if (s21_is_zero(*result)) {
      result_sign = POSITIVE;
      result_scale = 0;
    };

    s21_set_scale(result, result_scale);
    s21_set_sign(result, result_sign);
  }

  return status_code;
}