#include <stdint.h>
#include <stdlib.h>

#include "../big_decimal/big_decimal.h"
#include "../internal/decimal_internal.h"
#include "../s21_decimal.h"

static int align_scales(big_decimal* value1_big, big_decimal* value2_big,
                        int scale1, int scale2, int* result_scale);
static int calculate_with_signs(const big_decimal* value1_big,
                                const big_decimal* value2_big, int sign1,
                                int sign2, big_decimal* big_result,
                                int* result_sign);

int s21_add(s21_decimal value1, s21_decimal value2, s21_decimal* result) {
  int status_code = S21_DECIMAL_OK;
  if (result == NULL) return S21_DECIMAL_TOO_LARGE;

  s21_clear_decimal(result);

  big_decimal value1_big = {{0}}, value2_big = {{0}};
  from_decimal_to_big(value1, &value1_big);
  from_decimal_to_big(value2, &value2_big);

  int result_scale = 0;

  int scale1 = s21_get_scale(value1);
  int scale2 = s21_get_scale(value2);

  status_code =
      align_scales(&value1_big, &value2_big, scale1, scale2, &result_scale);

  int result_sign = 0;

  int sign1 = s21_get_sign(value1);
  int sign2 = s21_get_sign(value2);

  big_decimal big_result = {{0}};
  if (status_code == S21_DECIMAL_OK) {
    status_code = calculate_with_signs(&value1_big, &value2_big, sign1, sign2,
                                       &big_result, &result_sign);
  }

  if (status_code == S21_DECIMAL_OK) {
    status_code =
        big_decimal_normalize(&big_result, &result_scale, result_sign);
  }

  if (status_code == S21_DECIMAL_OK) {
    from_big_to_decimal(&big_result, result);

    s21_set_scale(result, result_scale);
    s21_set_sign(result, result_sign);
  }

  return status_code;
}

static int align_scales(big_decimal* value1_big, big_decimal* value2_big,
                        int scale1, int scale2, int* result_scale) {
  int status_code = S21_DECIMAL_OK;

  int scale_dif = scale1 - scale2;

  if (scale_dif > 0) {
    status_code = big_decimal_scale(value2_big, scale_dif);
    *result_scale = scale1;
  } else if (scale_dif < 0) {
    status_code = big_decimal_scale(value1_big, -scale_dif);
    *result_scale = scale2;
  } else {
    *result_scale = scale1;
  }

  return status_code;
}

static int calculate_with_signs(const big_decimal* value1_big,
                                const big_decimal* value2_big, int sign1,
                                int sign2, big_decimal* big_result,
                                int* result_sign) {
  int status_code = S21_DECIMAL_OK;

  if (sign1 == sign2) {
    status_code = big_decimal_add(value1_big, value2_big, big_result);
    *result_sign = sign1;
  } else {
    int compare_result = big_decimal_compare(value1_big, value2_big);
    if (compare_result == 1) {
      status_code = big_decimal_sub(value1_big, value2_big, big_result);
      *result_sign = sign1;
    } else if (compare_result == -1) {
      status_code = big_decimal_sub(value2_big, value1_big, big_result);
      *result_sign = sign2;
    } else {
      status_code = big_decimal_sub(value1_big, value2_big, big_result);
      *result_sign = POSITIVE;
    }
  }

  return status_code;
}