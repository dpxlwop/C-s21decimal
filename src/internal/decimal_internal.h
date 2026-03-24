#ifndef DECIMAL_INTERNAL_H
#define DECIMAL_INTERNAL_H

#include "../s21_decimal.h"

/**
 * @brief Нормализует decimal - приводит их к одному кол-ву знаков после запятой
 * @param value1 - указатель на первый decimal
 * @param value2 - указатель на второй decimal
 * @return 0 при успехе, 1 при переполнении
 */
int s21_normalize_decimals(s21_decimal* value1, s21_decimal* value2);

/**
 * @brief Умножает decimal на 10
 * @param value - указатель на decimal
 * @return 0 - при успехе, 1 - при переполнении
 */
int s21_multiply_by_ten(s21_decimal* value);

/**
 * @brief Обнуляет decimal
 * @param value - указатель на decimal
 */
void s21_clear_decimal(s21_decimal* value);

/**
 * Устанавливает знак decimal
 * @param value Указатель на decimal
 * @param int Значения бита знака, 0 - X > 0; 1 - X < 0
 */
void s21_set_sign(s21_decimal* value, int sign);

/**
 * Возвращает знак decimal
 * @param value Decimal
 * @return Значение бита знака, 0 - X > 0; 1 - X < 0
 */
int s21_get_sign(s21_decimal value);

/**
 * Устанавливает значение экспоненты в decimal
 * @param value Указатель на decimal
 * @param scale Значение экспоненты
 * @return 0 - при успехе, -1 - значение экспоненты меньше нуля, > 0 - разность
 * переданного значения экспоненты и максимально допустимого значения (32 - 28 =
 * 4)
 */
int s21_set_scale(s21_decimal* value, int scale);

/**
 * Получает значение экспоненты в decimal
 * @param value Decimal
 * @return  Значение экспоненты
 */
int s21_get_scale(s21_decimal value);

/**
 * Проверка на 0 мантиссу
 * @param value Decimal
 * @return 0 - мантисса != 0, 1 - мантисса = 0
 */
int s21_is_zero(s21_decimal value);

int s21_is_less_handle(s21_decimal value1, s21_decimal value2);
int s21_compare_same_sign_decimals(s21_decimal value1, s21_decimal value2,
                                   int value1_sign, int value2_sign);

#endif