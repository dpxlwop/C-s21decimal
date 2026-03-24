#ifndef TEST_H
#define TEST_H

#include <check.h>
#include <stdio.h>
#include <stdlib.h>

#include "../internal/decimal_internal.h"
#include "../s21_decimal.h"

#define MAX_UINT 4294967295U

#define ZERO_DECIMAL (s21_decimal){{0, 0, 0, 0}};
#define ZERO_DECIMAL_NEGATIVE (s21_decimal){{0, 0, 0, 1u << 31}};
#define ONE_DECIMAL (s21_decimal){{1, 0, 0, 0}};
#define ONE_DECIMAL_NEGATIVE (s21_decimal){{1, 0, 0, 1u << 31}};
#define MAX_DECIMAL \
  (s21_decimal) {{MAX_UINT, MAX_UINT, MAX_UINT, 0}}
#define MIN_DECIMAL \
  (s21_decimal) {{MAX_UINT, MAX_UINT, MAX_UINT, 1u << 31}}

/* Macros for creating decimal values */
#define DECIMAL(bits0, bits1, bits2, scale, sign)                  \
  (s21_decimal) {                                                  \
    {                                                              \
      bits0, bits1, bits2, (scale << 16) | (sign ? (1u << 31) : 0) \
    }                                                              \
  }

Suite* truncate_suite(void);
Suite* round_suite(void);
Suite* floor_suite(void);
Suite* negate_suite(void);
Suite* compare_suite(void);
Suite* converters_suite(void);
Suite* add_suite(void);
Suite* sub_suite(void);
Suite* mul_suite(void);
Suite* div_suite(void);

#endif
