#include <cstring>
#include <cerrno>
#include <iostream>
#include <stdexcept>
#include <unistd.h>

#include "authenticator.h"
#include "calculator.h"
#include "db.h"
#include "server.h"

/**
 * @file server.cpp
 * @brief Файл реализации для модуля сервера.
 * @date 26.11.2026
 * @author Борискин Я. С.
*/

Socket::Socket()
{
    fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd == -1)
    {
        throw std::runtime_error(std::string("Ошибка при создании сокета: ") + std::strerror(errno));
    }
}

Socket::~Socket()
{
    close(fd);
}

int Socket::get() const
{
    return fd;
}

void Server::start()
{
    try
    {
        Socket server_socket;
        int server_fd = server_socket.get();

        memset(&server_struct, 0, sizeof(server_struct));
        server_struct.sin_addr.s_addr = INADDR_ANY;
        server_struct.sin_family = AF_INET;
        server_struct.sin_port = htons(port);
        
        if (bind(server_fd, (sockaddr*)&server_struct, sizeof(server_struct)) == -1)
        {
            throw std::runtime_error(std::string("Ошибка при присоединении порта: ") + std::strerror(errno));
        }

        std::cout << "Сервер запущен на порту: " << std::to_string(port) << '\n';

        logger.write(Logging::Info, "Сервер запущен на порту " + std::to_string(port));

        if ((listen(server_fd, 1)) == -1)
        {
            throw std::runtime_error(std::string("Ошибка при прослушивании: ") + std::strerror(errno));
        }

        while (true)
        {
            memset(&client_struct, 0, sizeof(client_struct));
            socklen_t client_len = sizeof(client_struct);
            int client_fd = accept(server_fd, (sockaddr*)&client_struct, &client_len);
            if (client_fd == -1)
            {
                logError(Logging::Error, std::string("Ошибка при принятии соединения: ") + std::strerror(errno));
                continue;
            }

            Socket client_socket(client_fd);

            try
            {
                handleClient(client_fd);
            }
            catch (const std::out_of_range& ex)
            {
                logError(Logging::Warn, ex.what());
            }
            catch (const std::exception& ex)
            {
                logError(Logging::Error, ex.what());
            }
        }
    }
    catch (const std::exception& ex)
    {
        try
        {
            logger.write(Logging::Fatal, ex.what());
            logger.write(Logging::Info, "Остановка сервера...");
        }
        catch(const std::exception& ex)
        {
            std::cerr << ex.what() << '\n';
        }
        throw;
    }
}

void Server::receiveExact(int client_fd, void* data, ssize_t bytes)
{
    ssize_t recv_bytes = 0;
    while (recv_bytes < bytes)
    {
        ssize_t recv_byte = recv(client_fd, (char*)data + recv_bytes, bytes - recv_bytes, 0);
        if (recv_byte == -1)
        {
            throw std::runtime_error(std::string("Произошла ошибка при получении данных: ") + std::strerror(errno));
        }
        if (recv_byte == 0)
        {
            throw std::runtime_error("Были обработаны не все данные, клиент закрыл соединение!");
        }
        recv_bytes += recv_byte;
    }
}

std::string Server::receiveLogin(int client_fd)
{
    std::string login(64, '\0');
    
    ssize_t recv_byte = recv(client_fd, login.data(), login.size(), 0);
    
    if (recv_byte == -1)
    {
        throw std::runtime_error(std::string("Произошла ошибка при получении данных: ") + std::strerror(errno));
    }
    if (recv_byte == 0)
    {
        throw std::runtime_error("Клиент закрыл соединение, не прислав логин");
    }

    login.resize(recv_byte);

    std::size_t null_pos = login.find('\0');
    if (null_pos != std::string::npos)
    {
        login.resize(null_pos);
    }
    return login;
}

std::vector<std::uint16_t> Server::receiveVector(int client_fd)
{
    std::uint32_t vector_size;
    receiveExact(client_fd, &vector_size, sizeof(vector_size));

    if (vector_size > MAX_SIZE_VECTOR)
    {
        throw std::out_of_range("Клиент ввёл большое количество чисел");
    }

    std::vector<std::uint16_t> numbers;
    numbers.reserve(vector_size);

    for (std::uint32_t i = 0; i < vector_size; ++i)
    {
        std::uint16_t number;
        receiveExact(client_fd, &number, sizeof(number));
        numbers.push_back(number);
    }
    return numbers;
}

void Server::sendData(int client_fd, const void* data, ssize_t to_send_bytes)
{
    ssize_t send_bytes = 0;
    while (send_bytes < to_send_bytes)
    {
        ssize_t bytes = send(client_fd, (const char*)data + send_bytes, to_send_bytes - send_bytes, MSG_NOSIGNAL);
        if (bytes == -1)
        {
            throw std::runtime_error(std::string("Ошибка при отправке данных") + std::strerror(errno));
        }
        if (bytes == 0)
        {
            throw std::runtime_error(std::string("Ошибка при отправке данных"));
        }
        send_bytes += bytes;
    }
}

bool Server::authenticate(int client_fd)
{
    std::string login = receiveLogin(client_fd);

    User user = database.findUser(login);
    
    if (user.LOGIN.empty())
    {
        logError(Logging::Warn, "Пользователь не найден в базе данных");
        sendData(client_fd, "ERR", 3);
        return false;
    }
    std::string salt = auth.genSalt();
    sendData(client_fd, salt.data(), salt.size());
    
    char hash_buff[64];
    receiveExact(client_fd, hash_buff, sizeof(hash_buff));

    std::string hash(hash_buff, sizeof(hash_buff));

    if (auth.checkHash(salt, user.PASSWORD, hash))
    {
        sendData(client_fd, "OK", 2);
        return true;
    }
    logError(Logging::Warn, std::string("Пользователь ввёл неверный пароль"));
    sendData(client_fd, "ERR", 3);
    return false;
}

void Server::handleClient(int client_fd)
{
    if (!authenticate(client_fd))
    {
        return;
    }
    processVectors(client_fd);
}

void Server::processVectors(int client_fd)
{
    std::uint32_t vector_count;
    receiveExact(client_fd, &vector_count, sizeof(vector_count));
    
    if (vector_count > MAX_VECTORS)
    {
        throw std::out_of_range("Клиент передал большее количество векторов, чем требуется");
    }

    Calculator calculator;
    for (std::uint32_t i = 0; i < vector_count; ++i)
    {
        auto numbers = receiveVector(client_fd);
        auto result = calculator.calcVector(numbers);
        
        sendData(client_fd, &result, sizeof(result));
    }
}

void Server::logError(Logging::LevelLog level, const std::string& msg)
{
    try
    {
        logger.write(level, msg);
    }
    catch (const std::exception& log_err)
    {
        std::cerr << "Ошибка логгера: " << log_err.what() << '\n';
    }
}