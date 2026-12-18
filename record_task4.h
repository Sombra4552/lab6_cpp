/**
 * @file record_task4.h
 * @brief Заголовочный файл с объявлением класса Record (Задание 4)
 * @details Содержит класс Record с полями id и name, а также объявления
 *          операторов сравнения, порядка и вывода.
 */

#ifndef RECORD_TASK4_H
#define RECORD_TASK4_H

#include <string>
#include <ostream>

 /**
  * @brief Класс записи с идентификатором и именем
  * @details Используется для демонстрации шаблонного класса Buffer
  *          на пользовательском типе. Равенство и порядок определяются по полю id:
  *          одинаковый id означает равенство независимо от name.
  */
class Record {
private:
    int id;
    std::string name;

public:
    /**
     * @brief Конструктор по умолчанию
     * @details Создаёт запись с id = 0 и пустым именем
     */
    Record();

    /**
     * @brief Конструктор с параметрами
     * @param id Идентификатор записи
     * @param name Имя записи
     */
    Record(int id, const std::string& name);

    /**
     * @brief Получить идентификатор записи
     * @return Идентификатор записи
     */
    int getId() const;

    /**
     * @brief Получить имя записи
     * @return Имя записи
     */
    std::string getName() const;
};

/**
 * @brief Оператор равенства записей (сравнение по id)
 * @param a Первая запись
 * @param b Вторая запись
 * @return true, если идентификаторы равны (независимо от name)
 */
bool operator==(const Record& a, const Record& b);

/**
 * @brief Оператор неравенства записей (сравнение по id)
 * @param a Первая запись
 * @param b Вторая запись
 * @return true, если идентификаторы различаются
 */
bool operator!=(const Record& a, const Record& b);

/**
 * @brief Оператор порядка записей (сравнение по id)
 * @param a Первая запись
 * @param b Вторая запись
 * @return true, если id первой записи меньше id второй
 */
bool operator<(const Record& a, const Record& b);

/**
 * @brief Оператор вывода записи в поток
 * @param os Выходной поток
 * @param r Выводимая запись
 * @return Ссылка на выходной поток
 */
std::ostream& operator<<(std::ostream& os, const Record& r);

#endif