#include <iostream>
#include <exception>

#include "authenticator.h"
#include "cml.h"
#include "db.h"
#include "logging.h"
#include "server.h"

/**
 * @file vcalc.cpp
 * @brief Точка входа в программу.
 * @date 26.11.2026
 * @author Борискин Я. С.
*/

/**
 * @brief Функция точки входа.
 * @details Функция запускает сервер и основные модули.
 * @param [in] argc Количество аргументов в командной строке.
 * @param [in] argv Массив аргументов командной строки.
 * @return 0 При успешном завершении программы.
 * @return 1 При возникновении исключения.
*/
int main(int argc, char* argv[])
{
    try
    {
        cml args(argc, argv);

        if (!args.parse())
        {
            return 0;
        }

        Logging logger(args.getLogPath());

        DB database(args.getDbPath());
        try
        {
            database.load();
        }
        catch (const std::exception& ex)
        {
            logger.write(Logging::Fatal, ex.what());
            throw;
        }

        Authenticator auth;

        Server server(args.getPort(), database, auth, logger);
        server.start();
    }
    catch (const std::exception& ex)
    {
        std::cerr << ex.what() << '\n';
        return 1;
    }
    return 0;
}
