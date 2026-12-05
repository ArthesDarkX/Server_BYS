#pragma once

#include <arpa/inet.h>
#include <cstdint>
#include <sys/socket.h>
#include <netinet/in.h>
#include <vector>

#include "authenticator.h"
#include "db.h"
#include "logging.h"

/**
 * @file server.h
 * @brief Заголовочный файл для модуля сервер.
 * @details Содержит определения классов Server и Socket.
 * @date 26.11.2026
 * @author Борискин Я. С.
*/

/**
 * @brief Класс для организации работы сервера.
 * @details Осуществляет запуск сервера, приём и обработку
 * клиентских подключений, аутентификацию клиентов,
 * получение векторов и отправку результатов вычислений. 
*/
class Server
{
private:
    const int port; ///< Сетевой порт.
    DB& database; ///< Объект базы данных.
    Authenticator& auth; ///< Объект аутентификации.
    Logging& logger; ///< Объект логгера.

    const std::uint32_t MAX_VECTORS = 10000; ///< Максимально допустимое количество векторов.
    const std::uint32_t MAX_SIZE_VECTOR = 1000; ///< Максимально допустимый размер вектора.

    /**
     * @brief Обрабатывает подключение клиента.
     * @details Запускает процесс аутентификации, и вычисления векторов.
     * @param [in] client_fd Сетевой дескриптор клиента.
    */
    void handleClient(int client_fd);

    /**
     * @brief Принимает данные от клиента.
     * @param [in] client_fd Сетевой дескриптор клиента.
     * @param [in] data Указатель на буффер для записи данных.
     * @param [in] bytes Количество байт, которые необходимо принять.
     * @throws std::runtime_error Если произошла ошибка при получении данных или клиент закрыл соединение, до обработки всех данных.
    */
    void receiveExact(int client_fd, void* data, ssize_t bytes);

    /**
     * @brief Принимает логин от клиента.
     * @param [in] client_fd Сетевой дескриптор клиента.
     * @throws std::runtime_error Если произошла ошибка при получении данных или клиент закрыл соединение.
     * @return Логин клиента.
     * @note Логин клиента принимается одним приёмом данных, максимальный размер логина 64 байта.
    */
    std::string receiveLogin(int client_fd);

    /**
     * @brief Обрабатывает переданные клиентом векторы.
     * @details Вызывает функцию приёма векторов,
     * отправляет данные по каждому вычисленному вектору.
     * @param [in] client_fd Сетевой дескриптор клиента.
     * @throws std::out_of_range Если клиент передал большее количество векторов, чем допускается.
     * @note В функции присутствует защита от слишком большого количества векторов, при помощи константы MAX_VECTORS.
    */
    void processVectors(int client_fd);

    /**
     * @brief Принимает вектор от клиента.
     * @param client_fd Сетевой дескриптор клиента.
     * @throws std::out_of_range Если клиент ввёл большое количество чисел.
     * @return std::vector<std::uint16_t> Переданный вектор клиентом.
    */
    std::vector<std::uint16_t> receiveVector(int client_fd);

    /**
     * @brief Записывает сообщение в журнал.
     * @details Записывает информацию с уровнем важности в журнал программы.
     * В случае ошибки выводит информацию об ошибке в поток ошибок.
     * @param [in] level Уровень важности.
     * @param [in] msg Сообщение для записи в журнал.
    */
    void logError(Logging::LevelLog level, const std::string& msg);

    /**
     * @brief Отправляет данные клиенту.
     * @param [in] client_fd Сетевой дескриптор клиента.
     * @param [in] data Указатель на буффер, отправляемых данных.
     * @param [in] bytes Количество байт, которые необходимо отправить.
     * @throws std::runtime_error Если произошла ошибка при отправки данных.
     * @note В функции используется флаг MSG_NOSIGNAL, предотвращающий
     * отправку сигнала SIGPIPE при ошибке записи в закрытое соединение.
    */
    void sendData(int client_fd, const void* data, ssize_t bytes);

    /**
     * @brief Выполняет аутентификацию клиента.
     * @details Проверяет логин клиента на корректность и отправляет соль при успехе.
     * Проверяет переданный хеш клиентом на соответствие с сгенерированным хешем сервером.
     * @param [in] client_fd Сетевой дескриптор клиента.
     * @return true Если клиент прошёл аутентификацию.
     * @return false Если логин не найден или имеет некорректный формат, проверка пароля завершилась неудачно.
    */
    bool authenticate(int client_fd);
public:
    struct sockaddr_in server_struct; ///< Структура адреса сервера.
    struct sockaddr_in client_struct; ///< Структура адреса клиента.

    /**
     * @brief Создаёт объект сервера.
     * @details Сохраняет сетевой порт и объекты базы данных,
     * аутентификации и логирования, для корректной работы сервера.
     * @param [in] port Сетевой порт.
     * @param [in] database Ссылка на модуль базы данных.
     * @param [in] auth Ссылка на модуль аутентификации.
     * @param [in] logger Ссылка на модуль логирования.
    */
    Server(const int port, DB& database, Authenticator& auth, Logging& logger)
    : port(port), database(database), auth(auth), logger(logger) {};
    
    /**
     * @brief Функция запуска сервера.
     * @details Создаёт серверный сокет, выполняет привязку к указанному порту,
     * переводит сервер в режим прослушивания, обрабатывает входящие подключения.
     * 
     * @note Сервер работает в однопоточном режиме: клиенты обрабатываются последовательно.
     * 
     * @throws std::runtime_error Если не удалось создать сокет,
     * привязать порт или начать прослушивание.
     * @throws std::exception Если произошла фатальная ошибка,
     * приводящая к приостановке работы сервера.
    */
    void start();
};

/**
 * @brief Класс для управления сетевым дескриптором.
 * @details Обеспечивает создание, хранение, и
 * закрытие сокета при уничтожении объекта.
 */
class Socket
{
private:
    int fd; ///< Сетевой дескриптор.
public:
    /**
     * @brief Создаёт новый сокет.
     * @throws std::runtime_error Если не удалось создать сокет.
    */
    Socket();

    /**
     * @brief Создаёт объект для управления существующим сокетом.
     * @param [in] socket_fd Существующий дескриптор сокета.
     */
    Socket(const int socket_fd) : fd(socket_fd) {};

    Socket(const Socket&) = delete; ///< Запрет копирования объекта.
    Socket& operator=(const Socket&) = delete; ///< Запрет копирования присваиванием.

    /**
     * @brief Освобождает сетевой дескриптор.
     * @details Закрывает сокет при уничтожении объекта.
    */
    ~Socket();

    /**
     * @brief Возвращает сетевой дескриптор.
     * @return Сетевой дескриптор.
    */
    int get() const;
};