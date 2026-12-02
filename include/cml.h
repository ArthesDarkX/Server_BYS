#pragma once

#include <getopt.h>
#include <string>

/**
 * @file cml.h
 * @brief Заголовочный файл для модуля разбор параметров командной строки.
 * @details Содержит определение класса cml.
 * @date 26.11.2026
 * @author Борискин Я. С.
*/

extern struct option long_options[];

/**
 * @brief Класс для разбора параметров командной строки.
*/
class cml
{
private:
    std::string PATH_DB = "/etc/vcalc.conf"; ///< Путь к файлу базы данных
    std::string PATH_LOG = "/var/log/vcalc.log"; ///< Путь к файлу логирования
    unsigned PORT = 33333; ///< Сетевой порт

    const int arg_count;  ///< Количество переданных аргументов
    char** arg_values;  ///< Список аргументов
public:
    /**
     * @brief Создаёт объект разбора командной строки.
     * @details Устанавливает количество переданных параметров
     * и массив аргументов для разбора.
    */
    cml(int argc, char** argv) : arg_count(argc), arg_values(argv) {};
    
    /**
     * @brief Разбор параметров командной строки.
     * @details Разбирает каждый параметр командной строки,
     * и выполняет действие связанное с конкректным параметром.
     * @throw std::invalid_argument Если в параметре port:
     * - в начале присутсвуют недопустимые символы, кроме цифр,
     * - указано значение, которое не помещается в int,
     * - указаны недопустимые символы, кроме цифр,
     * - передано значение меньшее нуля.
     * @throw std::out_of_range Если в параметре port передано значение большее допустимого значения (65535).
     * @throw std::invalid_argument Если указана некорректная операция.
     * @return false Если была вызвана справка.
     * @return true Если разбор параметров завершился без ошибок.
    */
    bool parse();
    
    /**
     * @brief Вывод справки
     * @details Выводит справку по использованию программы
    */
    void help();

    /**
     * @brief Возвращает путь к файлу базы данных.
     * @return Путь к файлу базы данных.
    */
    const std::string& getDbPath() const { return PATH_DB; }

    /**
     * @brief Возвращает путь к журналу.
     * @return Путь к журналу.
    */
    const std::string& getLogPath() const { return PATH_LOG; }

    /**
     * @brief Возвращает сетевой порт.
     * @return Сетевой порт.
    */
    unsigned getPort() const { return PORT; }
};