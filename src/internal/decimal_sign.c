#include "decimal_internal.h"

void s21_set_sign(s21_decimal* value, int sign) {
  if (sign)
    value->bits[3] |= (1u << 31);
  else
    value->bits[3] &= ~(1u << 31);
}

int s21_get_sign(s21_decimal value) { return (value.bits[3] >> 31) & 1; }