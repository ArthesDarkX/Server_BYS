#pragma once

#include <string>

/**
 * @file authenticator.h
 * @brief Заголовочный файл для модуля аутентификации.
 * @details Содержит определение класса Authenticator.
 * @date 26.11.2026
 * @author Борискин Я. С.
*/

/**
 * @brief Класс аутентификации.
 * @details Класс генерирует соль и хеш,
 * а также проверяет сгенерированный хеш с хешем, переданным клиентом.
*/
class Authenticator
{
public:
    /**
     * @brief Функция генерации соли
     * @details Функция генерирует соль, переводит в шестнадцатеричный формат и возвращает её.
     * @return Соль в шестнадцатеричном формате.
    */
    std::string genSalt();

    /**
     * @brief Функция вычисления хеша соли и пароля.
     * @details Хеш вычисляется через функцию SHA-256.
     * @param [in] salt Соль.
     * @param [in] password Пароль клиента.
     * @return Хеш в шестнадцатеричном формате.
    */
    std::string genHash(const std::string& salt, const std::string& password);

    /**
     * @brief Функция проверки хеша сервера и клиента.
     * @details Проверка соответствия хеша клиента и ожидаемого хеша, сгенерированного сервером. 
     * @param [in] salt Соль.
     * @param [in] password Пароль клиента.
     * @param [in] hash_client Хеш, переданный клиентом.
     * @return true Если хеши совпадают.
     * @return false Если хеши различаются.
    */ 
    bool checkHash(const std::string& salt, const std::string& password, const std::string& hash_client);
};