#include "big_decimal.h"

#define BIG_DEC_MAX_LEN 58

static int bank_rounding(big_decimal* value, int scale);

static uint32_t divide_by_10(big_decimal* value);
static int multiply_by_10(big_decimal* value);
static int add_1(big_decimal* value);

static int is_overflow_96bit(const big_decimal* value);
static int is_zero(const big_decimal* value);

static void clear(big_decimal* value);

void from_decimal_to_big(const s21_decimal src, big_decimal* dst) {
  if (dst == NULL) return;

  clear(dst);

  for (int i = 0; i < 3; ++i) {
    dst->bits[i] = src.bits[i];
  }
}

void from_big_to_decimal(const big_decimal* src, s21_decimal* dst) {
  if (dst == NULL) return;

  for (int i = 0; i < 3; ++i) {
    dst->bits[i] = src->bits[i];
  }
}

int big_decimal_add(const big_decimal* value1, const big_decimal* value2,
                    big_decimal* result) {
  if (result == NULL) return S21_DECIMAL_TOO_LARGE;

  clear(result);

  uint64_t carry = 0;
  for (int i = 0; i < BIG_DEC_LEN; ++i) {
    uint64_t sum_buf = (uint64_t)value1->bits[i] + value2->bits[i] + carry;

    result->bits[i] = (uint32_t)(sum_buf & 0xFFFFFFFF);
    carry = sum_buf >> 32;
  }

  return (carry > 0) ? S21_DECIMAL_TOO_LARGE : S21_DECIMAL_OK;
}

int big_decimal_sub(const big_decimal* value1, const big_decimal* value2,
                    big_decimal* result) {
  if (result == NULL) return S21_DECIMAL_TOO_LARGE;

  clear(result);

  uint64_t borrow = 0;
  for (int i = 0; i < BIG_DEC_LEN; i++) {
    uint64_t diff_buf =
        (uint64_t)value1->bits[i] - (uint64_t)value2->bits[i] - borrow;

    result->bits[i] = (uint32_t)diff_buf;
    borrow = (diff_buf > 0xFFFFFFFF) ? 1 : 0;
  }

  return (borrow > 0) ? S21_DECIMAL_TOO_LARGE : S21_DECIMAL_OK;
}

int big_decimal_mul(const big_decimal* value1, const big_decimal* value2,
                    big_decimal* result) {
  if (result == NULL) return S21_DECIMAL_TOO_LARGE;

  clear(result);

  uint64_t carry = 0;
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      uint64_t mul_buf = (uint64_t)result->bits[i + j] +
                         ((uint64_t)value1->bits[j] * value2->bits[i]);

      result->bits[i + j] = mul_buf & 0xFFFFFFFF;
      carry = mul_buf >> 32;

      for (int k = i + j + 1; k < 6 && carry > 0; ++k) {
        uint64_t sum_buf = (uint64_t)result->bits[k] + carry;

        result->bits[k] = sum_buf & 0xFFFFFFFF;
        carry = sum_buf >> 32;
      }
    }
  }

  return (carry > 0) ? S21_DECIMAL_TOO_LARGE : S21_DECIMAL_OK;
}

int big_decimal_compare(const big_decimal* value1, const big_decimal* value2) {
  int result = 0;

  for (int i = BIG_DEC_LEN - 1; i >= 0 && result == 0; --i) {
    if (value1->bits[i] > value2->bits[i])
      result = 1;
    else if (value1->bits[i] < value2->bits[i])
      result = -1;
  }

  return result;
}

int big_decimal_normalize(big_decimal* value, int* result_scale, int sign) {
  int status_code = S21_DECIMAL_OK;

  int overflow_correction = 0;
  while (is_overflow_96bit(value)) {
    status_code = bank_rounding(value, 1);
    overflow_correction++;
  }

  *result_scale -= overflow_correction;
  while (*result_scale > 28) {
    status_code = bank_rounding(value, 1);
    (*result_scale)--;
  }

  if (is_zero(value) && *result_scale < 0)
    status_code = S21_DECIMAL_TOO_SMALL;
  else if (*result_scale < 0)
    status_code = sign ? S21_DECIMAL_TOO_SMALL : S21_DECIMAL_TOO_LARGE;

  return status_code;
}

int big_decimal_scale(big_decimal* value, int scale_dif) {
  int status_code = S21_DECIMAL_OK;
  if (scale_dif < -BIG_DEC_MAX_LEN) return S21_DECIMAL_TOO_SMALL;
  if (scale_dif > BIG_DEC_MAX_LEN) return S21_DECIMAL_TOO_LARGE;

  if (scale_dif > 0) {
    for (int i = 0; i < scale_dif && status_code == S21_DECIMAL_OK; ++i)
      status_code = multiply_by_10(value);
  } else if (scale_dif < 0) {
    for (int i = 0; i < -scale_dif; ++i) divide_by_10(value);
  }

  return status_code;
}

static int bank_rounding(big_decimal* value, int scale) {
  int status_code = S21_DECIMAL_OK;

  if (is_zero(value)) status_code = S21_DECIMAL_TOO_SMALL;

  for (int i = 0; i < scale && status_code == S21_DECIMAL_OK; ++i) {
    uint32_t remainder = divide_by_10(value);

    if (remainder > 5) {
      status_code = add_1(value);
    } else if (remainder == 5) {
      if ((value->bits[0] & 1) == 1) {
        status_code = add_1(value);
      }
    }
  }

  return status_code;
}

static uint32_t divide_by_10(big_decimal* value) {
  uint64_t remainder = 0;

  for (int i = BIG_DEC_LEN - 1; i >= 0; --i) {
    uint64_t current = (remainder << 32) | (value->bits[i] & 0xFFFFFFFFULL);

    value->bits[i] = (uint32_t)(current / 10);
    remainder = current % 10;
  }

  return (uint32_t)remainder;
}

static int multiply_by_10(big_decimal* value) {
  uint32_t carry = 0;

  for (int i = 0; i < BIG_DEC_LEN; ++i) {
    uint64_t temp = (uint64_t)value->bits[i] * 10 + carry;

    value->bits[i] = (uint32_t)temp;
    carry = temp >> 32;
  }

  return (carry > 0) ? S21_DECIMAL_TOO_LARGE : S21_DECIMAL_OK;
}

static int add_1(big_decimal* value) {
  uint32_t carry = 1;

  for (int i = 0; i < BIG_DEC_LEN && carry > 0; ++i) {
    uint64_t sum_buff = (uint64_t)value->bits[i] + carry;

    value->bits[i] = (uint32_t)(sum_buff & 0xFFFFFFFF);
    carry = (uint32_t)(sum_buff >> 32);
  }

  return (carry > 0) ? S21_DECIMAL_TOO_LARGE : S21_DECIMAL_OK;
}

static int is_overflow_96bit(const big_decimal* value) {
  return value->bits[3] != 0 || value->bits[4] != 0 || value->bits[5] != 0;
}

static int is_zero(const big_decimal* value) {
  int count = 0;

  for (int i = 0; i < BIG_DEC_LEN; ++i) {
    if (value->bits[i] != 0) count++;
  }

  return count == 0;
}

static void clear(big_decimal* value) {
  for (int i = 0; i < BIG_DEC_LEN; ++i) {
    value->bits[i] = 0;
  }
}