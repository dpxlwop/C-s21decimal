#include "../internal/decimal_internal.h"
#include "../s21_decimal.h"

int s21_floor(s21_decimal value, s21_decimal* result) {
  int status_code = S21_DECIMAL_OK;
  int scale = s21_get_scale(value);
  if (result && scale >= 0 && scale <= 28 &&
      (value.bits[3] & 0x7F000000) == 0) {
    s21_clear_decimal(result);
    s21_decimal int_part = {{0}};
    s21_decimal frac = {{0}};
    s21_decimal one = {{1, 0, 0, 0}};

    s21_truncate(value, &int_part);
    s21_sub(value, int_part, &frac);

    if (s21_get_sign(value) && !s21_is_zero(frac))
      status_code = s21_sub(int_part, one, result);
    else
      *result = int_part;
  } else
    status_code = S21_DECIMAL_TOO_LARGE;
  return status_code;
}