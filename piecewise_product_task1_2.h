/**
 * @file piecewise_product_task1_2.h
 * @brief Заголовочный файл с объявлением класса штучного товара (задания 1-2)
 * @details Содержит класс PiecewiseProduct, наследуемый от Product.
 */

#ifndef PIECEWISE_PRODUCT_TASK1_2_H
#define PIECEWISE_PRODUCT_TASK1_2_H

#include "product_task1_2.h"

 /**
  * @brief Класс "Штучный товар"
  * @details Наследуется от Product открыто (public).
  *          Вычисляет итоговую стоимость по формуле: n * p
  */
class PiecewiseProduct : public Product {
private:
    int n;
    double p;

public:
    /**
     * @brief Конструктор штучного товара
     * @param name Название товара
     * @param n Количество единиц (целое неотрицательное число)
     * @param p Цена за единицу (положительное число)
     * @throw std::invalid_argument При некорректных параметрах
     */
    PiecewiseProduct(const std::string& name, int n, double p);

    /**
     * @brief Вывести полную информацию о штучном товаре
     * @details Выводит название, тип, количество, цену и итоговую стоимость
     */
    void print() const override;

    /**
     * @brief Вычислить итоговую стоимость штучного товара
     * @return Итоговая стоимость по формуле n * p
     */
    double value() const override;
};

#endif