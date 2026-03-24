#include <stdint.h>
#include <stdlib.h>

#include "../big_decimal/big_decimal.h"
#include "../internal/decimal_internal.h"
#include "../s21_decimal.h"

int s21_div(s21_decimal value1, s21_decimal value2, s21_decimal* result) {
  int status_code = S21_DECIMAL_OK;
  if (result == NULL) return S21_DECIMAL_TOO_LARGE;
  if (s21_is_zero(value2)) return S21_DECIMAL_DIV_BY_ZERO;

  s21_clear_decimal(result);

  float float_val_1 = 0, float_val_2 = 0;
  s21_from_decimal_to_float(value1, &float_val_1);
  s21_from_decimal_to_float(value2, &float_val_2);

  float float_result = float_val_1 / float_val_2;

  status_code = s21_from_float_to_decimal(float_result, result);

  return status_code;
}