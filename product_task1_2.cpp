/**
 * @file product_task1_2.cpp
 * @brief Реализация методов абстрактного базового класса Product и всех производных классов (задания 1-2)
 * @details Содержит реализации конструкторов, методов print() и value() для классов:
 *          Product, PiecewiseProduct, WeightProduct, DiscountProduct.
 */

#include "product_task1_2.h"
#include "piecewise_product_task1_2.h"
#include "weight_product_task1_2.h"
#include "discount_product_task1_2.h"
#include <iostream>
#include <stdexcept>
#include <iomanip>

 /**
  * @brief Конструктор базового класса Product
  * @param name Название товара (непустая строка)
  * @throw std::invalid_argument Если название пустое
  */
Product::Product(const std::string& name) {
    if (name.empty()) {
        throw std::invalid_argument("Название товара не может быть пустым");
    }
    this->name = name;
}

/**
 * @brief Получить название товара
 * @return Название товара в виде строки
 */
std::string Product::getName() const {
    return name;
}

/**
 * @brief Вывести общую информацию о товаре
 */
void Product::printBaseInfo() const {
    std::cout << "  Название: " << name << std::endl;
}

/**
 * @brief Конструктор штучного товара
 * @param name Название товара
 * @param n Количество единиц (целое неотрицательное число)
 * @param p Цена за единицу (положительное число)
 * @throw std::invalid_argument При некорректных параметрах
 */
PiecewiseProduct::PiecewiseProduct(const std::string& name, int n, double p)
    : Product(name) {
    if (n < 0) {
        throw std::invalid_argument("Количество единиц не может быть отрицательным");
    }
    if (p <= 0) {
        throw std::invalid_argument("Цена за единицу должна быть положительным числом");
    }
    this->n = n;
    this->p = p;
}

/**
 * @brief Вывести полную информацию о штучном товаре
 */
void PiecewiseProduct::print() const {
    std::cout << "  Штучный товар" << std::endl;
    printBaseInfo();
    std::cout << "  Количество: " << n << " шт." << std::endl;
    std::cout << "  Цена за единицу: " << std::fixed << std::setprecision(2) << p << " руб." << std::endl;
    std::cout << "  Итоговая стоимость: " << std::fixed << std::setprecision(2) << value() << " руб." << std::endl;
}

/**
 * @brief Вычислить итоговую стоимость штучного товара
 * @return Итоговая стоимость по формуле n * p
 */
double PiecewiseProduct::value() const {
    return static_cast<double>(n) * p;
}

/**
 * @brief Конструктор весового товара
 * @param name Название товара
 * @param m Масса в кг (положительное число)
 * @param p Цена за кг (положительное число)
 * @throw std::invalid_argument При некорректных параметрах
 */
WeightProduct::WeightProduct(const std::string& name, double m, double p)
    : Product(name) {
    if (m <= 0) {
        throw std::invalid_argument("Масса должна быть положительным числом");
    }
    if (p <= 0) {
        throw std::invalid_argument("Цена за кг должна быть положительным числом");
    }
    this->m = m;
    this->p = p;
}

/**
 * @brief Вывести полную информацию о весовом товаре
 */
void WeightProduct::print() const {
    std::cout << "  Весовой товар" << std::endl;
    printBaseInfo();
    std::cout << "  Масса: " << std::fixed << std::setprecision(3) << m << " кг" << std::endl;
    std::cout << "  Цена за кг: " << std::fixed << std::setprecision(2) << p << " руб." << std::endl;
    std::cout << "  Итоговая стоимость: " << std::fixed << std::setprecision(2) << value() << " руб." << std::endl;
}

/**
 * @brief Вычислить итоговую стоимость весового товара
 * @return Итоговая стоимость по формуле m * p
 */
double WeightProduct::value() const {
    return m * p;
}

/**
 * @brief Конструктор товара со скидкой
 * @param name Название товара
 * @param n Количество единиц (целое неотрицательное число)
 * @param p Цена за единицу (положительное число)
 * @param k Скидка в процентах (от 0 до 100 включительно)
 * @throw std::invalid_argument При некорректных параметрах
 */
DiscountProduct::DiscountProduct(const std::string& name, int n, double p, double k)
    : Product(name) {
    if (n < 0) {
        throw std::invalid_argument("Количество единиц не может быть отрицательным");
    }
    if (p <= 0) {
        throw std::invalid_argument("Цена за единицу должна быть положительным числом");
    }
    if (k < 0 || k > 100) {
        throw std::invalid_argument("Скидка должна быть в диапазоне от 0 до 100 процентов");
    }
    this->n = n;
    this->p = p;
    this->k = k;
}

/**
 * @brief Вывести полную информацию о товаре со скидкой
 */
void DiscountProduct::print() const {
    std::cout << "  Товар со скидкой" << std::endl;
    printBaseInfo();
    std::cout << "  Количество: " << n << " шт." << std::endl;
    std::cout << "  Цена за единицу: " << std::fixed << std::setprecision(2) << p << " руб." << std::endl;
    std::cout << "  Скидка: " << std::fixed << std::setprecision(2) << k << "%" << std::endl;
    std::cout << "  Итоговая стоимость: " << std::fixed << std::setprecision(2) << value() << " руб." << std::endl;
}

/**
 * @brief Вычислить итоговую стоимость товара со скидкой
 * @return Итоговая стоимость по формуле n * p * (1 - k/100)
 */
double DiscountProduct::value() const {
    return static_cast<double>(n) * p * (1.0 - k / 100.0);
}