#include <stdint.h>

#include "../internal/decimal_internal.h"
#include "../s21_decimal.h"

int s21_from_int_to_decimal(int src, s21_decimal* dst) {
  int status_code = S21_DECIMAL_OK;

  if (dst) {
    s21_clear_decimal(dst);

    dst->bits[0] = dst->bits[1] = dst->bits[2] = dst->bits[3] = 0;

    if (src < 0) {
      s21_set_sign(dst, NEGATIVE);
      src *= -1;
    } else
      s21_set_sign(dst, POSITIVE);

    dst->bits[0] = src;
    dst->bits[1] = 0;
    dst->bits[2] = 0;
    s21_set_scale(dst, 0);
  } else
    status_code = 1;
  return status_code;
}

int s21_from_decimal_to_int(s21_decimal src, int* dst) {
  int scale = s21_get_scale(src);
  int sign = s21_get_sign(src);
  int status_code = S21_DECIMAL_OK;

  if (dst && src.bits[1] == 0 && src.bits[2] == 0) {
    unsigned int value = src.bits[0];

    for (int i = 0; i < scale; i++) {  // отброс дробной части
      value /= 10;
    }

    if (sign == POSITIVE) {
      if (value > (unsigned int)INT32_MAX) {
        status_code = S21_DECIMAL_TOO_LARGE;
      } else {
        *dst = (int)value;
      }
    } else {
      if (value > (unsigned int)INT32_MAX + 1) {
        status_code = S21_DECIMAL_TOO_SMALL;
      } else {
        *dst = -(int)value;
      }
    }
  } else {
    status_code = S21_DECIMAL_TOO_LARGE;
  }
  return status_code;
}