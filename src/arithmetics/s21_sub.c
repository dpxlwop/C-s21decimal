#include <stddef.h>

#include "../internal/decimal_internal.h"
#include "../s21_decimal.h"

int s21_sub(s21_decimal value1, s21_decimal value2, s21_decimal* result) {
  int status_code = S21_DECIMAL_OK;
  if (result == NULL) return S21_DECIMAL_TOO_LARGE;

  s21_clear_decimal(result);

  int sign2 = s21_get_sign(value2);

  s21_decimal value2_invert = value2;
  if (!s21_is_zero(value2)) {
    if (sign2 == NEGATIVE) {
      s21_set_sign(&value2_invert, POSITIVE);
    } else {
      s21_set_sign(&value2_invert, NEGATIVE);
    }
  }

  status_code = s21_add(value1, value2_invert, result);

  return status_code;
}
