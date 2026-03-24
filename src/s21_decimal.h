#ifndef S21_DECIMAL_H
#define S21_DECIMAL_H

#define POSITIVE 0
#define NEGATIVE 1

#define S21_DECIMAL_OK 0
#define S21_DECIMAL_TOO_LARGE 1
#define S21_DECIMAL_TOO_SMALL 2
#define S21_DECIMAL_DIV_BY_ZERO 3

#define S21_DECIMAL_COMPARE_TRUE 1
#define S21_DECIMAL_COMPARE_FALSE 0

#define S21_DECIMAL_CONVERT_ERROR 1
#define S21_DECIMAL_CALC_ERROR 1

typedef struct {
  int bits[4];
} s21_decimal;

///////////////////////////
// ARITHMETICS FUNCTIONS //
///////////////////////////

/**
 * @brief Складывает два decimal и записывает результат в *result
 * @param value1 decimal 1
 * @param value2 decimal 2
 * @param result указатель на decimal, в который должен быть записан результат
 * @return 0 - при успехе, 1 - число слишком большие, 2 - число слишком мало
 */
int s21_add(s21_decimal value1, s21_decimal value2, s21_decimal* result);

/**
 * @brief Вычитает два decimal и записывает результат в *result
 * @param value1 decimal 1
 * @param value2 decimal 2
 * @param result указатель на decimal, в который должен быть записан результат
 * @return 0 - при успехе, 1 - число слишком большие, 2 - число слишком мало
 */
int s21_sub(s21_decimal value1, s21_decimal value2, s21_decimal* result);

/**
 * @brief Перемножает два decimal и записывает результат в *result
 * @param value1 decimal 1
 * @param value2 decimal 2
 * @param result указатель на decimal, в который должен быть записан результат
 * @return 0 - при успехе, 1 - число слишком большое, 2 - число слишком
 * маленькое
 */
int s21_mul(s21_decimal value1, s21_decimal value2, s21_decimal* result);

/**
 * @brief Делит два decimal и записывает результат в *result
 * @param value1 decimal 1
 * @param value2 decimal 2
 * @param result указатель на decimal, в который должен быть записан результат
 * @return 0 - при успехе, 1 - число слишком большое, 2 - число слишком
 * маленькое
 */
int s21_div(s21_decimal value1, s21_decimal value2, s21_decimal* result);

////////////////////////////
//    COMPARE FUNCTIONS   //
////////////////////////////

/**
 * @brief Проверяет, меньше ли первое decimal число второго
 * @param value1 первое decimal число для сравнения
 * @param value2 второе decimal число для сравнения
 * @return 1 - если value1 < value2, иначе - 0
 */
int s21_is_less(s21_decimal value1, s21_decimal value2);

/**
 * @brief Проверяет, меньше или равно ли первое decimal число второго
 * @param value1 первое decimal число для сравнения
 * @param value2 второе decimal число для сравнения
 * @return 1 - если value1 <= value2, иначе - 0
 */
int s21_is_less_or_equal(s21_decimal value1, s21_decimal value2);

/**
 * @brief Проверяет, больше ли первое decimal число второго
 * @param value1 первое decimal число для сравнения
 * @param value2 второе decimal число для сравнения
 * @return 1 - если value1 > value2, иначе - 0
 */
int s21_is_greater(s21_decimal value1, s21_decimal value2);

/**
 * @brief Проверяет, больше или равно ли первое decimal число второго
 * @param value1 первое decimal число для сравнения
 * @param value2 второе decimal число для сравнения
 * @return 1 - если value1 >= value2, иначе - 0
 */
int s21_is_greater_or_equal(s21_decimal value1, s21_decimal value2);

/**
 * @brief Проверяет, равны ли два decimal числа
 * @param value1 первое decimal число для сравнения
 * @param value2 второе decimal число для сравнения
 * @return 1 - если value1 == value2, иначе - 0
 */
int s21_is_equal(s21_decimal value1, s21_decimal value2);

/**
 * @brief Проверяет, не равны ли два decimal числа
 * @param value1 первое decimal число для сравнения
 * @param value2 второе decimal число для сравнения
 * @return 1 - если value1 != value2, иначе - 0
 */
int s21_is_not_equal(s21_decimal value1, s21_decimal value2);

////////////////////////////
//    CONVERT FUNCTIONS   //
////////////////////////////

/**
 * @brief Конвертирует int в decimal
 * @param src Число для конвертации
 * @param dst Указатель на целевой decimal
 * @return 0 - при успехе, 1 - при ошибке
 */
int s21_from_int_to_decimal(int src, s21_decimal* dst);

/**
 * @brief Конвертирует decimal в int
 * @param src Исходный decimal
 * @param dst Указатель на целевой int
 * @return 0 - при успехе, 1 - при ошибке
 */
int s21_from_decimal_to_int(s21_decimal src, int* dst);

/**
 * @brief Конвертирует decimal в float
 * @param src Decimal для конвертации
 * @param dst Указатель на целевой float
 * @return 0 - при успехе, 1 - при ошибке
 */
int s21_from_decimal_to_float(s21_decimal src, float* dst);

/**
 * @brief Конвертирует float в decimal
 * @param src Число для конвертации
 * @param dst Указатель на целевой decimal
 * @return 0 - при успехе, 1 - при ошибке
 */
int s21_from_float_to_decimal(float src, s21_decimal* dst);

////////////////////////////
//     OTHER FUNCTIONS    //
////////////////////////////

/**
 * @brief Округляет указанное Decimal число до ближайшего целого числа в сторону
 * отрицательной бесконечности.
 * @param value исходное decimal число
 * @param result указатель на decimal для записи результата
 * @return 0 - при успехе, 1 - при ошибке
 */
int s21_floor(s21_decimal value, s21_decimal* result);

/**
 * @brief Округляет Decimal до ближайшего целого числа.
 * @param value исходное decimal число
 * @param result указатель на decimal для записи результата
 * @return 0 - при успехе, 1 - при ошибке
 */
int s21_round(s21_decimal value, s21_decimal* result);

/**
 * @brief Возвращает целые цифры указанного Decimal числа; любые дробные цифры
 * отбрасываются, включая конечные нули.
 * @param value исходное decimal число
 * @param result указатель на decimal для записи результата
 * @return 0 - при успехе, 1 - при ошибке
 */
int s21_truncate(s21_decimal value, s21_decimal* result);

/**
 * @brief Возвращает результат умножения указанного Decimal на -1.
 * @param value исходное decimal число
 * @param result указатель на decimal для записи результата
 * @return 0 - при успехе, 1 - при ошибке
 */
int s21_negate(s21_decimal value, s21_decimal* result);

#endif