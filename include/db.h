#pragma once

#include <fstream>
#include <string>
#include <unordered_map>

/**
 * @file db.h
 * @brief Заголовочный файл для модуля базы данных.
 * @details Содержит определения структуры User и класса DB.
 * @date 26.11.2026
 * @author Борискин Я. С.
*/

/**
 * @brief Структура хранящая данные о пользователе.
 * @details Содержит идентификатор пользователя и пароль,
 * загруженные из файла базы данных.
*/
struct User
{
    std::string LOGIN;  ///< Идентификатор пользователя
    std::string PASSWORD; ///< Пароль пользователя
};

/**
 * @brief Класс для управления базой данных.
 * @details Обеспечивает загрузку учётных даных из файла
 * и поиск пользователей по идентификатору. 
*/
class DB
{
private:
    const std::string PATH; ///< Путь к файлу базы данных.
    std::unordered_map<std::string, std::string> users; ///< Контейнер учётных записей.
public:
    /**
     * @brief Создание объекта базы данных.
     * @details Устанавливает путь к базе данных.
     * @param [in] path Путь к базе данных.
    */
    DB(const std::string& path) : PATH(path) {};

    /**
     * @brief Загружает базу данных.
     * @details В функции выполняются шаги:
     * 1. Загрузка файла базы данных.
     * 2. Чтение файла базы данных.
     * 3. Разбор строки логин:пароль.
     * 4. Добавление пользователя.
     * @throws std::runtime_error Если не удалось открыть файл базы данных.
     * @throw std::invalid_argument Если в строке при разборе не был найден разделитель.
     * @throw std::invalid_argument Если логин пустой.
     * @throw std::invalid_argument Если пароль пустой.
     * @throw std::logic_error Если пользователь уже существует.
    */
    void load();

    /**
     * @brief Осуществляет поиск пользователя.
     * @details Ищет пользователя по идентификатору в базе данных.
     * @param [in] login Идентификатор пользователя.
     * @return Объект пользователя если пользователь найден, иначе пустой объект.
    */
    User findUser(const std::string& login) const;
};