#pragma once

#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

/**
 * @file calculator.h
 * @brief Заголовочный файл для модуля калькулятора.
 * @details Содержит определение класса Calculator.
 * @date 26.11.2026
 * @author Борискин Я. С.
*/

/**
 * @brief Класс выполнения операций над вектором. 
 * @details Вычисляет произведение чисел вектора.
*/
class Calculator
{
public:
    /**
     * @brief Функция вычисления произведения элементов вектора
     * @details Функция перемножает все элементы переданного вектора.
     * Если результат превышает максимальное значение uint16_t,
     * то возвращается максимальное значение uint16_t.
     * @param [in] vector вектор чисел.
     * @return Результат вычисления.
     * @note Функция возвращает 0, если размер вектора равен нулю.
    */
    std::uint16_t calcVector(const std::vector<std::uint16_t>& vector);
};