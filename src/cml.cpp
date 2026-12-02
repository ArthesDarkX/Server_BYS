#include <cstring>
#include <iostream>
#include <stdexcept>

#include "cml.h"

/**
 * @file cml.cpp
 * @brief Файл реализации для модуля разбор параметров командной строки.
 * @date 26.11.2026
 * @author Борискин Я. С.
*/

/**
 * @brief Структура содержащая параметры командной строки
 * @details В данной структуре описаны параметры командной строки:
 * - help, краткое значение h — не обязательный параметр, отвечает за вывод справки
 * - database, краткое значение d — обязательный параметр, отвечает за установку пути к файлу базы данных
 * - port, краткое значение p — обязательный параметр, отвечает за установку сетевого порта
 * - log, краткое значение l — обязательный параметр, отвечает за установку пути к файлу логирования
*/
struct option long_options[] = {
    {"help", no_argument, nullptr, 'h'},
    {"database", required_argument, nullptr, 'd'},
    {"port", required_argument, nullptr, 'p'},
    {"log", required_argument, nullptr, 'l'},
    {0, 0, 0, 0}
};

bool cml::parse()
{
    if (arg_count == 1)
    {
        help();
        return false;
    }
    int opt;
    while ((opt = getopt_long(arg_count, arg_values, "hd:p:l:", long_options, nullptr)) != -1)
    {
        switch (opt)
        {
            case 'h':
                help();
                return false;
            case 'd':
                PATH_DB = optarg;
                break;
            case 'p':
                {
                    size_t pos;
                    int port;
                    try
                    {
                        port = std::stoi(optarg, &pos);
                    }
                    catch (const std::invalid_argument&)
                    {
                        throw std::invalid_argument("Указан некорректный порт: " + std::string(optarg));
                    }
                    catch (const std::out_of_range&)
                    {
                        throw std::out_of_range("Порт вне допустимого значения. Порт: " + std::string(optarg));
                    }
                    if (pos != std::strlen(optarg))
                    {
                       throw std::invalid_argument("Указан некорректный порт: " + std::string(optarg));
                    }
                    if (port < 0)
                    {
                        throw std::invalid_argument("Порт меньше 0");
                    }
                    if (port > 65535)
                    {
                        throw std::invalid_argument("Порт больше допустимого значения!");
                    }
                    PORT = port;
                    break;
                }
            case 'l':
                PATH_LOG = optarg;
                break;
            case '?':
                throw std::invalid_argument("Указана неизвестная опция!");
        }
    }
    return true;
}

void cml::help()
{
    std::cout << "Справка использования программы\n"
    << "./vcalc - запуск по умолчанию\n"
    << "-h (--help) - вывод справки\n"
    << "-p (--port) [port] - установка порта для запуска сервера, по умолчанию 33333\n"
    << "-d (--database) [path] - указание пути для файла базы данных, по умолчанию vcalc.conf\n"
    << "-l (--log) [path] - указание путь для файла логирования, по умолчанию vcalc.log\n"
    << "Пример запуска:\n"
    << "./vcalc -p 33333 -d vcalc.conf -l vcalc.log\n"; 
}