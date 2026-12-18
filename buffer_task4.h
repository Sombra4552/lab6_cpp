/**
 * @file buffer_task4.h
 * @brief Заголовочный файл с объявлением шаблонного класса Buffer (Задание 4)
 * @details Содержит объявление шаблонного класса Buffer, хранящего данные
 *          в закрытом поле типа std::vector<T>. Реализация находится в task4.cpp.
 */

#ifndef BUFFER_TASK4_H
#define BUFFER_TASK4_H

#include <vector>
#include <cstddef>

 /**
  * @brief Шаблонный класс-буфер с хранением элементов в std::vector<T>
  * @tparam T Тип хранимых элементов
  * @details Поддерживает добавление элемента в конец, чтение и запись по индексу
  *          (индексы с 0), а также методы size, empty и print.
  *          При обращении к несуществующему индексу (в том числе к пустому буферу)
  *          методы get и set выбрасывают std::out_of_range.
  */
template <typename T>
class Buffer {
private:
    std::vector<T> data;

public:
    /**
     * @brief Конструктор по умолчанию
     * @details Создаёт пустой буфер
     */
    Buffer();

    /**
     * @brief Получить количество элементов в буфере
     * @return Количество элементов (std::size_t)
     */
    std::size_t size() const;

    /**
     * @brief Проверить, пуст ли буфер
     * @return true, если буфер не содержит элементов, иначе false
     */
    bool empty() const;

    /**
     * @brief Вывести все элементы буфера в порядке хранения
     * @details Вывод использует operator<< для типа T
     */
    void print() const;

    /**
     * @brief Добавить элемент в конец буфера
     * @param x Добавляемое значение
     */
    void add(const T& x);

    /**
     * @brief Прочитать элемент по индексу (индексы с 0)
     * @param i Индекс элемента
     * @return Копия элемента по указанному индексу
     * @throw std::out_of_range Если индекс не существует или буфер пуст
     */
    T get(std::size_t i) const;

    /**
     * @brief Записать значение по индексу (индексы с 0)
     * @param i Индекс элемента
     * @param x Записываемое значение
     * @throw std::out_of_range Если индекс не существует или буфер пуст
     */
    void set(std::size_t i, const T& x);
};

#endif