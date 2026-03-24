#include "../internal/decimal_internal.h"
#include "../s21_decimal.h"

int s21_negate(s21_decimal value, s21_decimal* result) {
  int status_code = S21_DECIMAL_OK;
  int scale = s21_get_scale(value);
  if (result && scale >= 0 && scale <= 28 &&
      (value.bits[3] & 0x7F000000) == 0) {
    s21_clear_decimal(result);
    result->bits[0] = value.bits[0];
    result->bits[1] = value.bits[1];
    result->bits[2] = value.bits[2];
    s21_set_scale(result, scale);
    int sign = s21_get_sign(value);
    s21_set_sign(result, !sign);
  } else
    status_code = S21_DECIMAL_TOO_LARGE;
  return status_code;
}