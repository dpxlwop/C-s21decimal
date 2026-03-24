#include "../internal/decimal_internal.h"
#include "../s21_decimal.h"

int s21_truncate(s21_decimal value, s21_decimal* result) {
  int status_code = S21_DECIMAL_OK;
  int scale = s21_get_scale(value);
  if (result && scale >= 0 && scale <= 28) {
    s21_clear_decimal(result);
    *result = value;
    for (int i = 0; i < scale; i++) {  // столько итераций, сколько scale
      unsigned long long carry = 0;
      for (int j = 2; j >= 0; j--) {
        unsigned long long cur =
            (carry << 32) |
            (unsigned int)result->bits[j];  // остаток сдвигаем на 32 бита
        result->bits[j] =
            (unsigned int)(cur / 10);  // делим и записываем результат
        carry = cur % 10;
      }
    }
    s21_set_scale(result, 0);
  } else if (!result || scale > 28 || scale < 0)
    status_code = S21_DECIMAL_TOO_LARGE;
  else if (scale == 0) {
    *result = value;
    s21_set_scale(result, 0);
  }
  return status_code;
}