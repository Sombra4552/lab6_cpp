/**
 * @file weight_product_task1_2.h
 * @brief Заголовочный файл с объявлением класса весового товара (задания 1-2)
 * @details Содержит класс WeightProduct, наследуемый от Product.
 */

#ifndef WEIGHT_PRODUCT_TASK1_2_H
#define WEIGHT_PRODUCT_TASK1_2_H

#include "product_task1_2.h"

 /**
  * @brief Класс "Весовой товар"
  * @details Наследуется от Product открыто (public).
  *          Вычисляет итоговую стоимость по формуле: m * p
  */
class WeightProduct : public Product {
private:
    double m;
    double p;

public:
    /**
     * @brief Конструктор весового товара
     * @param name Название товара
     * @param m Масса в кг (положительное число)
     * @param p Цена за кг (положительное число)
     * @throw std::invalid_argument При некорректных параметрах
     */
    WeightProduct(const std::string& name, double m, double p);

    /**
     * @brief Вывести полную информацию о весовом товаре
     * @details Выводит название, тип, массу, цену за кг и итоговую стоимость
     */
    void print() const override;

    /**
     * @brief Вычислить итоговую стоимость весового товара
     * @return Итоговая стоимость по формуле m * p
     */
    double value() const override;
};

#endif