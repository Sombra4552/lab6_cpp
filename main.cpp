/**
 * @file main.cpp
 * @brief Общая главная функция с меню для выбора задания
 * @details Содержит меню для запуска заданий 1-2 (классы товаров)
 *          и задания 3 (шаблонная функция firstIndex).
 */

#include "piecewise_product_task1_2.h"
#include "weight_product_task1_2.h"
#include "discount_product_task1_2.h"
#include "task3.h"
#include "task4.h"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <iostream>
#include <vector>
#include <memory>
#include <limits>
#include <string>
#include <iomanip>

 /**
  * @brief Безопасный ввод целого числа с проверкой
  * @param prompt Подсказка для пользователя
  * @param min Минимально допустимое значение (по умолчанию 0)
  * @return Введённое целое число
  */
int readInt(const std::string& prompt, int min = 0) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= min) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Ошибка ввода. Пожалуйста, введите целое число не меньше " << min << "." << std::endl;
    }
}

/**
 * @brief Безопасный ввод положительного вещественного числа
 * @param prompt Подсказка для пользователя
 * @return Введённое положительное число
 */
double readPositiveDouble(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value > 0) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Ошибка ввода. Число должно быть положительным." << std::endl;
    }
}

/**
 * @brief Безопасный ввод процента (от 0 до 100)
 * @param prompt Подсказка для пользователя
 * @return Введённый процент
 */
double readPercentage(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= 0 && value <= 100) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Ошибка ввода. Процент должен быть в диапазоне от 0 до 100." << std::endl;
    }
}

/**
 * @brief Безопасный ввод непустой строки
 * @param prompt Подсказка для пользователя
 * @return Введённая непустая строка
 */
std::string readNonEmptyString(const std::string& prompt) {
    std::string value;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, value);
        if (!value.empty()) {
            return value;
        }
        std::cout << "Ошибка ввода. Строка не может быть пустой." << std::endl;
    }
}

/**
 * @brief Обработать один товар: вывести информацию и значение
 * @param product Указатель на объект товара
 * @param index Порядковый номер товара в коллекции
 * @details Демонстрирует полиморфный вызов методов через указатель на базовый класс
 */
void processProduct(const std::unique_ptr<Product>& product, size_t index) {
    std::cout << std::endl;
    std::cout << "Товар #" << index << std::endl;
    product->print();
    std::cout << "Вычисленное значение: " << std::fixed << std::setprecision(2)
        << product->value() << " руб." << std::endl;
}

/**
 * @brief Обработать всю коллекцию товаров
 * @param products Вектор уникальных указателей на товары
 * @details Выводит информацию о каждом товаре, вычисляет сумму, среднее и находит максимум
 */
void processCollection(const std::vector<std::unique_ptr<Product>>& products) {
    std::cout << std::endl;
    std::cout << " Обработка коллекции товаров" << std::endl;

    if (products.empty()) {
        std::cout << "Коллекция пуста. Нечего обрабатывать." << std::endl;
        std::cout << "Сумма значений: 0.00 руб." << std::endl;
        return;
    }

    for (size_t i = 0; i < products.size(); ++i) {
        processProduct(products[i], i + 1);
    }

    double sum = 0.0;
    double maxValue = std::numeric_limits<double>::lowest();
    size_t maxIndex = 0;

    for (size_t i = 0; i < products.size(); ++i) {
        double currentValue = products[i]->value();
        sum += currentValue;

        if (currentValue > maxValue) {
            maxValue = currentValue;
            maxIndex = i;
        }
    }

    double average = sum / products.size();

    std::cout << std::endl;
    std::cout << " Статистика коллекции" << std::endl;
    std::cout << "Количество товаров: " << products.size() << std::endl;
    std::cout << "Сумма значений: " << std::fixed << std::setprecision(2) << sum << " руб." << std::endl;
    std::cout << "Среднее значение: " << std::fixed << std::setprecision(2) << average << " руб." << std::endl;
    std::cout << "Максимальное значение: " << std::fixed << std::setprecision(2) << maxValue << " руб." << std::endl;
    std::cout << "Объект с максимальным значением: ";
    products[maxIndex]->print();
}

/**
 * @brief Запустить задания 1-2 (наследование, абстрактные классы, полиморфизм)
 * @details Создаёт коллекцию товаров и демонстрирует полиморфизм
 */
void runTasks1_2() {
    try {
        std::vector<std::unique_ptr<Product>> products;

        std::cout << std::endl;
        std::cout << "Создание коллекции товаров..." << std::endl;
        std::cout << std::endl;

        std::cout << "Создание штучного товара #1" << std::endl;
        std::string name1 = readNonEmptyString("Введите название: ");
        int n1 = readInt("Количество единиц (>= 0): ");
        double p1 = readPositiveDouble("Цена за единицу (> 0): ");
        products.push_back(std::make_unique<PiecewiseProduct>(name1, n1, p1));

        std::cout << std::endl << "Создание штучного товара #2 " << std::endl;
        std::string name2 = readNonEmptyString("Введите название: ");
        int n2 = readInt("Количество единиц (>= 0): ");
        double p2 = readPositiveDouble("Цена за единицу (> 0): ");
        products.push_back(std::make_unique<PiecewiseProduct>(name2, n2, p2));

        std::cout << std::endl << "Создание весового товара #1 " << std::endl;
        std::string name3 = readNonEmptyString("Введите название: ");
        double m3 = readPositiveDouble("Масса в кг (> 0): ");
        double p3 = readPositiveDouble("Цена за кг (> 0): ");
        products.push_back(std::make_unique<WeightProduct>(name3, m3, p3));

        std::cout << std::endl << "Создание весового товара #2 " << std::endl;
        std::string name4 = readNonEmptyString("Введите название: ");
        double m4 = readPositiveDouble("Масса в кг (> 0): ");
        double p4 = readPositiveDouble("Цена за кг (> 0): ");
        products.push_back(std::make_unique<WeightProduct>(name4, m4, p4));

        std::cout << std::endl << "Создание товара со скидкой #1 " << std::endl;
        std::string name5 = readNonEmptyString("Введите название: ");
        int n5 = readInt("Количество единиц (>= 0): ");
        double p5 = readPositiveDouble("Цена за единицу (> 0): ");
        double k5 = readPercentage("Скидка в % (0-100): ");
        products.push_back(std::make_unique<DiscountProduct>(name5, n5, p5, k5));

        std::cout << std::endl << "Создание товара со скидкой #2 " << std::endl;
        std::string name6 = readNonEmptyString("Введите название: ");
        int n6 = readInt("Количество единиц (>= 0): ");
        double p6 = readPositiveDouble("Цена за единицу (> 0): ");
        double k6 = readPercentage("Скидка в % (0-100): ");
        products.push_back(std::make_unique<DiscountProduct>(name6, n6, p6, k6));

        std::cout << std::endl;
        std::cout << "Коллекция успешно создана. Всего товаров: " << products.size() << std::endl;

        processCollection(products);

        std::cout << std::endl;
        std::cout << " Очистка коллекции..." << std::endl;
        products.clear();
        std::cout << "Коллекция очищена. Размер: " << products.size() << std::endl;
        std::cout << std::endl;
        std::cout << " Обработка пустой коллекции" << std::endl;
        processCollection(products);

    }
    catch (const std::exception& e) {
        std::cerr << "Критическая ошибка: " << e.what() << std::endl;
    }
}

/**
 * @brief Безопасный ввод пункта меню
 * @param min Минимально допустимое значение
 * @param max Максимально допустимое значение
 * @return Введённый пункт меню
 */
int readMenuChoice(int min, int max) {
    int value;
    while (true) {
        std::cout << "Выберите задание: ";
        if (std::cin >> value && value >= min && value <= max) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Ошибка ввода. Введите число от " << min << " до " << max << "." << std::endl;
    }
}

/**
 * @brief Главная функция программы
 * @return Код возврата (0 — успех)
 * @details Настраивает кодовую страницу консоли UTF-8, содержит меню
 *          для выбора задания и запускает соответствующую демонстрацию
 */
int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    while (true) {
        std::cout << std::endl;
        
        std::cout << " Лабораторная работа №6" << std::endl;
        
        std::cout << "1. Задания 1-2: Наследование, абстрактные классы, полиморфизм" << std::endl;
        std::cout << "2. Задание 3: Шаблонная функция firstIndex" << std::endl;
        std::cout << "3. Задание 4: Шаблонный класс Buffer" << std::endl;
        std::cout << "0. Выход" << std::endl;

        int choice = readMenuChoice(0, 3);

        if (choice == 0) {
            std::cout << "Выход из программы." << std::endl;
            break;
        }

        if (choice == 1) {
            std::cout << std::endl;
            std::cout << " Задания 1-2. Наследование, абстрактные классы," << std::endl;
            std::cout << " полиморфизм" << std::endl;
            
            runTasks1_2();
        }
        else if (choice == 2) {
            std::cout << std::endl;
            runTask3();
        }
        else if (choice == 3) {
            std::cout << std::endl;
            try {
                runTask4();
            }
            catch (const std::exception& e) {
                std::cerr << "Ошибка: " << e.what() << std::endl;
            }
        }
    }

    return 0;
}