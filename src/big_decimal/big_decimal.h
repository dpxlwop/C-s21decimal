#ifndef BIG_DECIMAL_H
#define BIG_DECIMAL_H

#include <stdint.h>
#include <stdio.h>

#include "../s21_decimal.h"

/**
 * @file big_decimal.h
 * @brief Расширенный 192-битный decimal для промежуточных вычислений.
 *
 * Предоставляет расширенную версию decimal на 192 бита (6×32 бит) для точных
 * промежуточных вычислений с последующей нормализацией до стандартного
 * 96-битного decimal. Используется в s21_add, s21_sub, s21_mul для избежания
 * потери точности.
 */

#define BIG_DEC_LEN 6
/**
 * @brief Расширенный decimal на 192 бита.
 *
 * Хранит мантиссу в виде шести 32-битных слов (bits[0] - младшее слово).
 * Не хранит scale и sign — они обрабатываются на уровне s21_decimal операций.
 */
typedef struct {
  uint32_t
      bits[BIG_DEC_LEN]; /**< Массив 32-битных слов мантиссы (little-endian) */
} big_decimal;

/**
 * @brief Конвертирует s21_decimal в big_decimal.
 * @param src Исходный decimal (96 бит)
 * @param dst Указатель на целевой big_decimal (192 бита)
 * @note Копирует только мантиссу (первые 96 бит), остальные биты обнуляются.
 */
void from_decimal_to_big(const s21_decimal src, big_decimal* dst);

/**
 * @brief Конвертирует big_decimal в s21_decimal с проверкой переполнения.
 * @param src Исходный big_decimal (192 бита)
 * @param dst Указатель на целевой s21_decimal (96 бит)
 * @warning Копируются только младшие 96 бит. Если старшие 96 бит не нулевые,
 *          следует предварительно нормализовать число через
 * big_decimal_normalize().
 */
void from_big_to_decimal(const big_decimal* src, s21_decimal* dst);

/**
 * @brief Сложение двух big_decimal.
 * @param value1 Первое слагаемое
 * @param value2 Второе слагаемое
 * @param result Указатель на результат
 * @return S21_OK (0) при успехе, S21_TOO_LARGE (1) при переполнении 192 бит
 * @note Переполнение 192 бит возможно только при сложении чисел, близких к
 * 2^192
 */
int big_decimal_add(const big_decimal* value1, const big_decimal* value2,
                    big_decimal* result);

/**
 * @brief Вычитание двух big_decimal.
 * @param value1 Уменьшаемое
 * @param value2 Вычитаемое
 * @param result Указатель на результат
 * @return S21_OK (0) при успехе, S21_TOO_LARGE (1) если |value1| < |value2|
 * (отрицательный результат)
 * @note Реализовано через прямой алгоритм вычитания с заимствованием
 */
int big_decimal_sub(const big_decimal* value1, const big_decimal* value2,
                    big_decimal* result);

/**
 * @brief Умножение двух big_decimal (десятичных мантисс).
 * @param value1 Первый множитель (младшие 96 бит = мантисса десят. числа)
 * @param value2 Второй множитель (младшие 96 бит = мантисса десят. числа)
 * @param result Указатель на результат (192 бита)
 * @return S21_OK (0) при успехе, S21_TOO_LARGE (1) при переполнении 192 бит
 * @note Умножаются только младшие 96 бит (3 слова) каждого операнда.
 *       Старшие 96 бит игнорируются. Результат умножения двух 96-битных
 *       мантисс занимает до 192 бит и полностью помещается в result.
 */
int big_decimal_mul(const big_decimal* value1, const big_decimal* value2,
                    big_decimal* result);

/**
 * @brief Сравнение двух big_decimal.
 * @param value1 Первое число
 * @param value2 Второе число
 * @return 1 если value1 > value2, -1 если value1 < value2, 0 если равны
 * @note Сравнивает только мантиссы (знаки обрабатываются на уровне s21_decimal)
 */
int big_decimal_compare(const big_decimal* value1, const big_decimal* value2);

/**
 * @brief Нормализация big_decimal к стандартному decimal.
 *
 * Выполняет:
 * 1. Деление на 10 с банковским округлением, пока число > 96 бит
 * 2. Уменьшение scale до 28 (если необходимо)
 *
 * @param value Указатель на нормализуемое число (модифицируется)
 * @param result_scale Указатель на текущий scale (модифицируется)
 * @param sign Значение знака (+ или -) нормализуемого числа
 * @return S21_OK (0), S21_TOO_LARGE (1) если scale стал отрицательным,
 *         S21_TOO_SMALL (2) если число стало нулём после нормализации
 */
int big_decimal_normalize(big_decimal* value, int* result_scale, int sign);

/**
 * @brief Масштабирование big_decimal (умножение/деление на степень 10).
 * @param value Указатель на число (модифицируется)
 * @param scale_dif Разница scale: положительная — умножение на 10^scale_dif,
 *                  отрицательная — деление на 10^|scale_dif|
 * @return S21_OK (0), S21_TOO_LARGE (1) при переполнении при умножении,
 *         S21_TOO_SMALL (2) если |scale_dif| > BIG_DEC_MAX_LEN
 * @note BIG_DEC_MAX_LEN = 58 (максимальное десятичных цифр в 192 битах)
 */
int big_decimal_scale(big_decimal* value, int scale_dif);

#endif