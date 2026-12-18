/**
 * @file discount_product_task1_2.h
 * @brief Заголовочный файл с объявлением класса товара со скидкой (задания 1-2)
 * @details Содержит класс DiscountProduct, наследуемый от Product.
 */

#ifndef DISCOUNT_PRODUCT_TASK1_2_H
#define DISCOUNT_PRODUCT_TASK1_2_H

#include "product_task1_2.h"

 /**
  * @brief Класс "Товар со скидкой"
  * @details Наследуется от Product открыто (public).
  *          Вычисляет итоговую стоимость по формуле: n * p * (1 - k/100)
  */
class DiscountProduct : public Product {
private:
    int n;
    double p;
    double k;

public:
    /**
     * @brief Конструктор товара со скидкой
     * @param name Название товара
     * @param n Количество единиц (целое неотрицательное число)
     * @param p Цена за единицу (положительное число)
     * @param k Скидка в процентах (от 0 до 100 включительно)
     * @throw std::invalid_argument При некорректных параметрах
     */
    DiscountProduct(const std::string& name, int n, double p, double k);

    /**
     * @brief Вывести полную информацию о товаре со скидкой
     * @details Выводит название, тип, количество, цену, скидку и итоговую стоимость
     */
    void print() const override;

    /**
     * @brief Вычислить итоговую стоимость товара со скидкой
     * @return Итоговая стоимость по формуле n * p * (1 - k/100)
     */
    double value() const override;
};

#endif