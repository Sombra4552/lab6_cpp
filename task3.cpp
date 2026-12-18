/**
 * @file task3.cpp
 * @brief Реализация шаблонной функции firstIndex и демонстрации Задания 3
 * @details Содержит определение шаблона firstIndex с явными инстанциациями
 *          для типов int, double, std::string, а также функцию runTask3.
 */

#include "task3.h"
#include <iostream>
#include <string>
#include <locale>
#include <cstddef>

 /**
  * @brief Определение шаблонной функции firstIndex
  * @tparam T Тип элементов коллекции
  * @param vec Входная коллекция (не изменяется)
  * @param x Значение для поиска
  * @return Индекс первого элемента, равного x, или -1, если элемент не найден
  */
template <typename T>
int firstIndex(const std::vector<T>& vec, const T& x) {
    for (std::size_t i = 0; i < vec.size(); ++i) {
        if (vec[i] == x) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

/**
 * @brief Явная инстанциация шаблона для типа int
 */
template int firstIndex<int>(const std::vector<int>& vec, const int& x);

/**
 * @brief Явная инстанциация шаблона для типа double
 */
template int firstIndex<double>(const std::vector<double>& vec, const double& x);

/**
 * @brief Явная инстанциация шаблона для типа std::string
 */
template int firstIndex<std::string>(const std::vector<std::string>& vec, const std::string& x);

/**
 * @brief Вывести вектор элементов в стандартный поток вывода (шаблон)
 * @tparam T Тип элементов вектора
 * @param vec Вектор для вывода
 */
template <typename T>
void printVector(const std::vector<T>& vec) {
    std::cout << "[";
    for (std::size_t i = 0; i < vec.size(); ++i) {
        std::cout << vec[i];
        if (i + 1 < vec.size()) std::cout << ", ";
    }
    std::cout << "]";
}

/**
 * @brief Вывести вектор строк в стандартный поток вывода (перегрузка)
 * @param vec Вектор строк для вывода
 */
void printVector(const std::vector<std::string>& vec) {
    std::cout << "[";
    for (std::size_t i = 0; i < vec.size(); ++i) {
        std::cout << "\"" << vec[i] << "\"";
        if (i + 1 < vec.size()) std::cout << ", ";
    }
    std::cout << "]";
}

/**
 * @brief Вывести значение элемента (шаблон)
 * @tparam T Тип значения
 * @param value Значение для вывода
 */
template <typename T>
void printValue(const T& value) {
    std::cout << value;
}

/**
 * @brief Вывести строковое значение (перегрузка)
 * @param value Строка для вывода
 */
void printValue(const std::string& value) {
    std::cout << "\"" << value << "\"";
}

/**
 * @brief Запустить один тест шаблонной функции firstIndex
 * @tparam T Тип элементов коллекции
 * @param testName Название теста
 * @param vec Входной вектор
 * @param x Искомое значение
 * @details Выводит название теста, вектор, искомое значение и результат функции
 */
template <typename T>
void runTest(const std::string& testName, const std::vector<T>& vec, const T& x) {
    int result = firstIndex(vec, x);
    std::cout << testName << ": vec = ";
    printVector(vec);
    std::cout << ", x = ";
    printValue(x);
    std::cout << " => firstIndex = " << result << std::endl;
}

/**
 * @brief Запустить демонстрацию Задания 3 (шаблонная функция firstIndex)
 * @details Выполняет тестирование функции firstIndex на типах int, double, std::string,
 *          включая пустой вектор, один элемент и повторяющиеся элементы.
 */
void runTask3() {
    std::cout << " Задание 3. Шаблонная функция firstIndex" << std::endl;
    std::cout << std::endl;

    std::cout << "Тип int" << std::endl;
    runTest<int>("Пустой вектор", std::vector<int>{}, 5);
    runTest<int>("Один элемент (найден)", std::vector<int>{5}, 5);
    runTest<int>("Один элемент (не найден)", std::vector<int>{3}, 5);
    runTest<int>("Повторяющиеся элементы", std::vector<int>{1, 2, 3, 2, 1}, 2);
    runTest<int>("Элемент не найден", std::vector<int>{1, 2, 3, 4}, 5);
    runTest<int>("Элемент в конце", std::vector<int>{1, 2, 3, 5}, 5);
    std::cout << std::endl;

    std::cout << "Тип double" << std::endl;
    runTest<double>("Пустой вектор", std::vector<double>{}, 5.5);
    runTest<double>("Один элемент (найден)", std::vector<double>{5.5}, 5.5);
    runTest<double>("Один элемент (не найден)", std::vector<double>{3.3}, 5.5);
    runTest<double>("Повторяющиеся элементы", std::vector<double>{1.1, 2.2, 3.3, 2.2, 1.1}, 2.2);
    runTest<double>("Элемент не найден", std::vector<double>{1.1, 2.2, 3.3}, 5.5);
    runTest<double>("Элемент в конце", std::vector<double>{1.1, 2.2, 3.3, 5.5}, 5.5);
    std::cout << std::endl;

    std::cout << "Тип std::string" << std::endl;
    runTest<std::string>("Пустой вектор", std::vector<std::string>{}, "apple");
    runTest<std::string>("Один элемент (найден)", std::vector<std::string>{"apple"}, "apple");
    runTest<std::string>("Один элемент (не найден)", std::vector<std::string>{"banana"}, "apple");
    runTest<std::string>("Повторяющиеся элементы", std::vector<std::string>{"a", "b", "c", "b", "a"}, "b");
    runTest<std::string>("Элемент не найден", std::vector<std::string>{"a", "b", "c"}, "z");
    runTest<std::string>("Элемент в конце", std::vector<std::string>{"a", "b", "c", "apple"}, "apple");
    std::cout << std::endl;

    std::cout << " Задание 3 выполнено успешно." << std::endl;
}