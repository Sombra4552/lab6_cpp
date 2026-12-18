/**
 * @file task4.cpp
 * @brief Реализация шаблонного класса Buffer, класса Record и демонстрации Задания 4
 * @details Содержит определения методов Buffer с явными инстанциациями
 *          для типов int, std::string, Record, реализацию Record и функцию runTask4.
 */

#include "task4.h"
#include "buffer_task4.h"
#include "record_task4.h"
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <cstddef>

 /**
  * @brief Конструктор записи по умолчанию
  */
Record::Record() : id(0), name("") {
}

/**
 * @brief Конструктор записи с параметрами
 * @param id Идентификатор записи
 * @param name Имя записи
 */
Record::Record(int id, const std::string& name) : id(id), name(name) {
}

/**
 * @brief Получить идентификатор записи
 * @return Идентификатор записи
 */
int Record::getId() const {
    return id;
}

/**
 * @brief Получить имя записи
 * @return Имя записи
 */
std::string Record::getName() const {
    return name;
}

/**
 * @brief Оператор равенства записей (сравнение по id)
 * @param a Первая запись
 * @param b Вторая запись
 * @return true, если идентификаторы равны
 */
bool operator==(const Record& a, const Record& b) {
    return a.getId() == b.getId();
}

/**
 * @brief Оператор неравенства записей (сравнение по id)
 * @param a Первая запись
 * @param b Вторая запись
 * @return true, если идентификаторы различаются
 */
bool operator!=(const Record& a, const Record& b) {
    return !(a == b);
}

/**
 * @brief Оператор порядка записей (сравнение по id)
 * @param a Первая запись
 * @param b Вторая запись
 * @return true, если id первой записи меньше id второй
 */
bool operator<(const Record& a, const Record& b) {
    return a.getId() < b.getId();
}

/**
 * @brief Оператор вывода записи в поток
 * @param os Выходной поток
 * @param r Выводимая запись
 * @return Ссылка на выходной поток
 */
std::ostream& operator<<(std::ostream& os, const Record& r) {
    os << "(id=" << r.getId() << ", name=\"" << r.getName() << "\")";
    return os;
}

/**
 * @brief Конструктор буфера по умолчанию
 */
template <typename T>
Buffer<T>::Buffer() : data() {
}

/**
 * @brief Получить количество элементов в буфере
 * @return Количество элементов
 */
template <typename T>
std::size_t Buffer<T>::size() const {
    return data.size();
}

/**
 * @brief Проверить, пуст ли буфер
 * @return true, если буфер пуст
 */
template <typename T>
bool Buffer<T>::empty() const {
    return data.empty();
}

/**
 * @brief Вывести все элементы буфера в порядке хранения
 */
template <typename T>
void Buffer<T>::print() const {
    std::cout << "Buffer: [";
    for (std::size_t i = 0; i < data.size(); ++i) {
        std::cout << data[i];
        if (i + 1 < data.size()) std::cout << ", ";
    }
    std::cout << "]" << std::endl;
}

/**
 * @brief Добавить элемент в конец буфера
 * @param x Добавляемое значение
 */
template <typename T>
void Buffer<T>::add(const T& x) {
    data.push_back(x);
}

/**
 * @brief Прочитать элемент по индексу
 * @param i Индекс элемента (с 0)
 * @return Копия элемента
 * @throw std::out_of_range Если индекс не существует или буфер пуст
 */
template <typename T>
T Buffer<T>::get(std::size_t i) const {
    if (i >= data.size()) {
        throw std::out_of_range("Buffer::get: индекс выходит за границы буфера");
    }
    return data[i];
}

/**
 * @brief Записать значение по индексу
 * @param i Индекс элемента (с 0)
 * @param x Записываемое значение
 * @throw std::out_of_range Если индекс не существует или буфер пуст
 */
template <typename T>
void Buffer<T>::set(std::size_t i, const T& x) {
    if (i >= data.size()) {
        throw std::out_of_range("Buffer::set: индекс выходит за границы буфера");
    }
    data[i] = x;
}

/**
 * @brief Явная инстанциация шаблонного класса для типа int
 */
template class Buffer<int>;

/**
 * @brief Явная инстанциация шаблонного класса для типа std::string
 */
template class Buffer<std::string>;

/**
 * @brief Явная инстанциация шаблонного класса для типа Record
 */
template class Buffer<Record>;

/**
 * @brief Демонстрация работы Buffer на одном типе
 * @tparam T Тип элементов буфера
 * @param title Название демонстрируемого типа
 * @param items Набор из не менее пяти элементов (включая повтор) для добавления
 * @param replacement Значение для демонстрации метода set
 * @details Проверяет пустой буфер, добавление, print, size, empty,
 *          get и set с корректными и некорректными индексами
 */
template <typename T>
void demoBufferType(const std::string& title, const std::vector<T>& items, const T& replacement) {
    std::cout << "Тип " << title << std::endl;

    Buffer<T> buffer;
    std::cout << "Пустой буфер: empty() = " << (buffer.empty() ? "true" : "false")
        << ", size() = " << buffer.size() << std::endl;
    buffer.print();

    try {
        buffer.get(0);
    }
    catch (const std::out_of_range& e) {
        std::cout << "Обработано исключение get(0) на пустом буфере: " << e.what() << std::endl;
    }

    try {
        buffer.set(0, items[0]);
    }
    catch (const std::out_of_range& e) {
        std::cout << "Обработано исключение set(0, ...) на пустом буфере: " << e.what() << std::endl;
    }

    for (std::size_t i = 0; i < items.size(); ++i) {
        buffer.add(items[i]);
    }
    std::cout << "После добавления " << items.size() << " элементов (включая повтор):" << std::endl;
    buffer.print();
    std::cout << "empty() = " << (buffer.empty() ? "true" : "false")
        << ", size() = " << buffer.size() << std::endl;

    std::cout << "get(0) = " << buffer.get(0) << std::endl;
    std::cout << "get(" << buffer.size() - 1 << ") = " << buffer.get(buffer.size() - 1) << std::endl;

    try {
        buffer.get(buffer.size() + 5);
    }
    catch (const std::out_of_range& e) {
        std::cout << "Обработано исключение get по неверному индексу: " << e.what() << std::endl;
    }

    buffer.set(1, replacement);
    std::cout << "После set(1, ...):" << std::endl;
    buffer.print();

    try {
        buffer.set(buffer.size() + 5, replacement);
    }
    catch (const std::out_of_range& e) {
        std::cout << "Обработано исключение set по неверному индексу: " << e.what() << std::endl;
    }

    std::cout << std::endl;
}

/**
 * @brief Запустить демонстрацию Задания 4 (шаблонный класс Buffer)
 * @details Демонстрирует работу всех методов Buffer на типах int, std::string
 *          и Record, включая пустой контейнер, повторяющиеся элементы,
 *          обработку неверных индексов, равенство и порядок Record по id.
 */
void runTask4() {
    std::cout << " Задание 4. Шаблонный класс Buffer" << std::endl;
    std::cout << std::endl;

    demoBufferType<int>("int", std::vector<int>{10, 20, 30, 20, 40}, 99);

    demoBufferType<std::string>("std::string",
        std::vector<std::string>{"apple", "banana", "cherry", "banana", "date"},
        std::string("melon"));

    demoBufferType<Record>("Record",
        std::vector<Record>{Record(1, "Ivanov"), Record(2, "Petrov"), Record(3, "Sidorov"),
        Record(2, "Petrov copy"), Record(4, "Kozlov")},
        Record(3, "Sidorov new"));

    std::cout << "Record: равенство и порядок по id" << std::endl;
    Record a(2, "Petrov");
    Record b(2, "Petrov copy");
    Record c(3, "Sidorov");
    std::cout << "a = " << a << ", b = " << b << ", c = " << c << std::endl;
    std::cout << "a == b (одинаковый id, разные name): " << ((a == b) ? "true" : "false") << std::endl;
    std::cout << "a != c: " << ((a != c) ? "true" : "false") << std::endl;
    std::cout << "a < c (порядок по id): " << ((a < c) ? "true" : "false") << std::endl;
    std::cout << std::endl;

    std::cout << " Задание 4 выполнено успешно." << std::endl;
}