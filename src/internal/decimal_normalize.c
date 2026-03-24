#include <stdint.h>

#include "decimal_internal.h"

int s21_normalize_decimals(s21_decimal* value1, s21_decimal* value2) {
  int status_code = S21_DECIMAL_OK;

  int exp1 = (value1->bits[3] >> 16) & 0xFF;
  int exp2 = (value2->bits[3] >> 16) & 0xFF;

  if (exp1 != exp2) {
    s21_decimal* smaller;
    int target_exp;

    if (exp1 < exp2) {
      smaller = value1;
      target_exp = exp2;
    } else {
      smaller = value2;
      target_exp = exp1;
    }

    int diff = exp1 - exp2;
    if (diff < 0) diff = -diff;

    for (int i = 0; i < diff; i++) {
      if (s21_multiply_by_ten(smaller)) {
        status_code = 1;
        i = diff;
      }
    }

    int current_sign = s21_get_sign(*smaller);
    s21_set_scale(smaller, target_exp);
    s21_set_sign(smaller, current_sign);
    s21_set_scale(value1, target_exp);
    s21_set_scale(value2, target_exp);
  }

  return status_code;
}

int s21_multiply_by_ten(s21_decimal* value) {
  s21_decimal original = *value;
  uint64_t carry = 0;

  for (int i = 0; i < 3; i++) {
    uint64_t temp = (uint64_t)value->bits[i] << 1 | carry;
    value->bits[i] = temp & 0xFFFFFFFF;
    carry = temp >> 32;
  }

  s21_decimal temp_val = original;
  carry = 0;
  for (int i = 0; i < 3; i++) {
    uint64_t temp = (uint64_t)temp_val.bits[i] << 3 | carry;
    temp_val.bits[i] = temp & 0xFFFFFFFF;
    carry = temp >> 32;
  }

  carry = 0;
  for (int i = 0; i < 3; i++) {
    uint64_t sum =
        (uint64_t)value->bits[i] + temp_val.bits[i] + (carry & 0xFFFFFFFF);
    value->bits[i] = sum & 0xFFFFFFFF;
    carry = sum >> 32;
  }

  return carry ? 1 : 0;
}

void s21_clear_decimal(s21_decimal* value) {
  for (int i = 0; i < 4; i++) {
    value->bits[i] = 0;
  }
}