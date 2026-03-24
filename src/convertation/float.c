#include <math.h>
#include <stdio.h>

#include "../internal/decimal_internal.h"
#include "../s21_decimal.h"

int s21_from_float_to_decimal(float src, s21_decimal* dst) {
  int status_code = (!dst || isnan(src) || isinf(src));

  if (!status_code) {
    s21_clear_decimal(dst);
    int sign = signbit(src);
    *dst = (s21_decimal){0};
    // Максимальное значение decimal: 2^96 - 1
    if (fabsf(src) > 7.9228162514264337593543950335e+28f) {
      status_code = 1;
    } else if (src == 0.0f) {
      s21_set_sign(dst, sign);
    } else if (fabsf(src) < 1e-28f) {
      status_code = 1;
    } else {
      double temp = (double)fabsf(src);
      int scale = 0;
      // Находим масштаб: умножаем на 10 пока число не станет целым
      // Останавливаемся если число > 1e15
      while (scale < 28 && (temp != floor(temp)) && temp < 1e15) {
        temp *= 10.0;
        scale++;
      }
      // Если всё ещё не целое после 28 итераций, обрезаем
      if (scale > 28) scale = 28;
      // Преобразуем в целое число с использованием 96-битного представления
      double bits_value_d = round(temp);
      // Проверяем переполнение
      if (bits_value_d > 7.9228162514264337593543950335e+28) {
        status_code = 1;
      } else {
        // Распределяем число по трём 32-битным словам
        unsigned int bits0 = (unsigned int)fmod(bits_value_d, 4294967296.0);
        unsigned int bits1 =
            (unsigned int)fmod(bits_value_d / 4294967296.0, 4294967296.0);
        unsigned int bits2 = (unsigned int)fmod(
            bits_value_d / (4294967296.0 * 4294967296.0), 4294967296.0);

        dst->bits[0] = bits0;
        dst->bits[1] = bits1;
        dst->bits[2] = bits2;

        s21_set_scale(dst, scale);
        s21_set_sign(dst, sign);
      }
    }
  }
  return status_code;
}

int s21_from_decimal_to_float(s21_decimal src, float* dst) {
  int status_code = S21_DECIMAL_OK;
  if (dst) {
    double temp = 0.0;
    double p = 1.0;

    // Собираем 96-битное число в double
    for (int i = 0; i < 3; i++) {
      temp += (unsigned int)src.bits[i] * p;
      p *= 4294967296.0;  // 2^32
    }

    int scale = s21_get_scale(src);
    temp /= pow(10, scale);

    if (s21_get_sign(src)) temp *= -1.0;

    *dst = (float)temp;

  } else
    status_code = S21_DECIMAL_TOO_LARGE;
  return status_code;
}