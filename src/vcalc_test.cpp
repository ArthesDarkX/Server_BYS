#include <UnitTest++/UnitTest++.h>

#include <cstdint>
#include <cctype>
#include <iostream>
#include <fstream>
#include <optional>
#include <string>
#include <unistd.h>

#include "authenticator.h"
#include "calculator.h"
#include "cml.h"
#include "db.h"
#include "logging.h"

std::optional<std::string> read_file(const std::string& path)
{
    std::ifstream file(path);

    if (!file)
    {
        std::cerr << "Не удалось открыть файл" << '\n';
        return std::nullopt;
    }

    std::string file_content;
    std::string line;

    while(std::getline(file, line))
    {
        file_content += line + '\n';
    }

    file.close();
    return file_content;
}

SUITE(TEST_Calculator)
{
    TEST(NormalMultiplication) //Тест №1.1
    {
        Calculator calculator;
    
        std::vector<std::uint16_t> numbers = {1, 2, 3, 4, 5};
    
        CHECK_EQUAL(120, calculator.calcVector(numbers));
    }

    TEST(MultiplicationByOneElement) //Тест №1.2
    {
        Calculator calculator;
    
        std::vector<std::uint16_t> numbers = {10};
    
        CHECK_EQUAL(10, calculator.calcVector(numbers));
    }
    
    TEST(MultiplicationByZero) //Тест №1.3
    {
        Calculator calculator;
    
        std::vector<std::uint16_t> numbers = {2, 0, 5};
    
        CHECK_EQUAL(0, calculator.calcVector(numbers));
    }
    
    TEST(MultiplicationOverflow) //Тест №1.4
    {
        Calculator calculator;
    
        std::vector<std::uint16_t> numbers = {300, 300};
    
        CHECK_EQUAL(65535, calculator.calcVector(numbers));
    }
    
    TEST(MuliplicationMaximumValue) //Тест №1.5
    {
        Calculator calculator;
    
        std::vector<std::uint16_t> numbers = {65535, 1};
    
        CHECK_EQUAL(65535, calculator.calcVector(numbers));
    }
    
    TEST(MultiplicationByEmptyVector) //Тест №1.6
    {
        Calculator calculator;
    
        std::vector<std::uint16_t> numbers;
    
        CHECK_EQUAL(0, calculator.calcVector(numbers));
    }
    
    TEST(MultiplicationByOne) //Тест №1.7
    {
        Calculator calculator;
    
        std::vector<std::uint16_t> numbers = {1, 1, 1};
    
        CHECK_EQUAL(1, calculator.calcVector(numbers));
    }
}

SUITE(TEST_Authenticator)
{
    TEST(SaltLength) //Тест №2.1
    {
        Authenticator auth;
    
        std::string salt = auth.genSalt();
    
        CHECK_EQUAL(16, salt.size());
    }
    
    TEST(SaltIsHexString) //Тест №2.2
    {
        Authenticator auth;
    
        std::string salt = auth.genSalt();
    
        bool valid = true;
    
        for (char symbol : salt)
        {
            if (!std::isxdigit(static_cast<unsigned char>(symbol)))
            {
                valid = false;
                break;
            }
        }
    
        CHECK(valid);
    }
    
    TEST(SaltGeneration) //Тест №2.3
    {
        Authenticator auth;
    
        std::string salt1 = auth.genSalt();
        std::string salt2 = auth.genSalt();
    
        CHECK(salt1 != salt2);
    }
    
    TEST(HashLength) //Тест №2.4
    {
        Authenticator auth;
    
        std::string hash = auth.genHash("1234567890ABCDEF", "password");
    
        CHECK_EQUAL(64, hash.size());
    }
    
    TEST(VerifyHash) //Тест №2.5
    {
        Authenticator auth;
    
        std::string hash1 = auth.genHash("salt", "password");
        std::string hash2 = auth.genHash("salt", "password");
    
        CHECK_EQUAL(hash1, hash2);
    }
    
    TEST(DifferentPasswords) //Тест №2.6
    {
        Authenticator auth;
    
        std::string hash1 = auth.genHash("salt", "password1");
        std::string hash2 = auth.genHash("salt", "password2");
    
        CHECK(hash1 != hash2);
    }
    
    TEST(CorrectPassword) //Тест №2.7
    {
        Authenticator auth;
    
        std::string salt = "1234567890ABCDEF";
        std::string password = "password";
    
        std::string hash = auth.genHash(salt, password);
    
        CHECK(auth.checkHash(salt, password, hash));
    }
    
    TEST(IncorrectPassword) //Тест №2.8
    {
        Authenticator auth;
    
        std::string salt = "1234567890ABCDEF";
        std::string hash = auth.genHash(salt, "password");
        
        CHECK(!auth.checkHash(salt, "wrong_password", hash));
    }
    
    TEST(CheckHash) //Тест №2.9
    {
        Authenticator auth;
        
        std::string salt = "1234567890ABCDEF";
        std::string result = "F63B15EA6AB06E3D0FEFC87C7A919419E6EFE00DF6793AEF373C2538E9A24180";
    
        CHECK_EQUAL(result, auth.genHash(salt, "hash"));
    }
}

SUITE(TEST_DB)
{

    TEST(LoadUsers) //Тест №3.1
    {
        const std::string path = "tests/test.conf"; 
    
        DB database(path);
        database.load();
    
        User user = database.findUser("ivan");
    
        CHECK_EQUAL(std::string("ivan"), user.LOGIN);
        CHECK_EQUAL(std::string("password1"), user.PASSWORD);
    
    }
    
    TEST(FindMissingUser) //Тест №3.2
    {
        const std::string path = "tests/test.conf"; 
    
        DB database(path);
        database.load();
    
        User user = database.findUser("unknown");
    
        CHECK(user.LOGIN.empty());
        CHECK(user.PASSWORD.empty());
    
    }
    
    TEST(EmptyFile) //Тест №3.3
    {
        const std::string path = "tests/empty.conf";
    
        DB database(path);
    
        database.load();
    
        User user = database.findUser("ivan");
    
        CHECK(user.LOGIN.empty());
    
    }
    
    TEST(MissingFile) //Тест №3.4
    {
        const std::string path = "";
    
        DB database(path);
    
        CHECK_THROW(database.load(), std::runtime_error);
    }

    TEST(MissingSeparator) //Тест №3.5
    {
        const std::string path = "tests/missing_separator.conf";

        DB database(path);

        CHECK_THROW(database.load(), std::invalid_argument);
    }
    
    TEST(EmptyLogin) //Тест №3.6
    {
        const std::string path = "tests/empty_login.conf";
    
        DB database(path);
    
        CHECK_THROW(database.load(), std::invalid_argument);
    }
    
    TEST(EmptyPassword) //Тест №3.7
    {
        const std::string path = "tests/empty_password.conf";
    
        DB database(path);
    
        CHECK_THROW(database.load(), std::invalid_argument);
    }
    
    TEST(DuplicateUser) //Тест №3.8
    {
        const std::string path = "tests/duplicate_user.conf";
    
        DB database(path);
    
        CHECK_THROW(database.load(), std::logic_error);
    }
}

SUITE(TEST_CML)
{

    TEST (DefaultArguments) //Тест №4.1
    {
        char arg0[] = "vcalc";
        char* argv[] = {arg0, nullptr};
    
        optind = 0;
        opterr = 0;

        cml args(1, argv);
    
        CHECK(args.parse());
    }
    
    TEST(SetPort) //Тест №4.2
    {
        char arg0[] = "vcalc";
        char arg1[] = "-p";
        char arg2[] = "12345";
    
        optind = 0;
        opterr = 0;

        char* argv[] = {arg0, arg1, arg2, nullptr};
    
        cml args(3, argv);
    
        CHECK(args.parse());
        CHECK_EQUAL(12345, args.getPort());
    }
    
    TEST(SetDatabasePath) //Тест №4.3
    {
        char arg0[] = "vcalc";
        char arg1[] = "-d";
        char arg2[] = "tests/test.conf";
    
        char* argv[] = {arg0, arg1, arg2, nullptr};
    
        optind = 0;
        opterr = 0;
        
        cml args(3, argv);
    
        CHECK(args.parse());
        CHECK_EQUAL(std::string("tests/test.conf"), args.getDbPath());
    }
    
    TEST(SetLogPath) //Тест №4.4
    {
        char arg0[] = "vcalc";
        char arg1[] = "-l";
        char arg2[] = "tests/test.log";
    
        char* argv[] = {arg0, arg1, arg2, nullptr};
    
        optind = 0;
        opterr = 0;
        
        cml args(3, argv);
    
        CHECK(args.parse());
        CHECK_EQUAL(std::string("tests/test.log"), args.getLogPath());
    }
    
    TEST(PortZero) //Тест №4.5
    {
        char arg0[] = "vcalc";
        char arg1[] = "-p";
        char arg2[] = "0";
    
        char* argv[] = {arg0, arg1, arg2, nullptr};
    
        optind = 0;
        opterr = 0;
        
        cml args(3, argv);
    
        CHECK(args.parse());
        CHECK_EQUAL(0, args.getPort());
    }
    
    TEST(NegativePort) //Тест №4.6
    {
        char arg0[] = "vcalc";
        char arg1[] = "-p";
        char arg2[] = "-1";
    
        char* argv[] = {arg0, arg1, arg2, nullptr};
    
        optind = 0;
        opterr = 0;
        
        cml args(3, argv);
    
        CHECK_THROW(args.parse(), std::invalid_argument);
    }
    
    TEST(PortTooLarge) //Тест №4.7
    {
        char arg0[] = "vcalc";
        char arg1[] = "-p";
        char arg2[] = "65536";
    
        char* argv[] = {arg0, arg1, arg2, nullptr};
    
        optind = 0;
        opterr = 0;
        
        cml args(3, argv);
    
        CHECK_THROW(args.parse(), std::invalid_argument);
    }
    
    TEST(NonNumericPort) //Тест №4.8
    {
        char arg0[] = "vcalc";
        char arg1[] = "-p";
        char arg2[] = "abc";
    
        char* argv[] = {arg0, arg1, arg2, nullptr};
    
        optind = 0;
        opterr = 0;
        
        cml args(3, argv);
    
        CHECK_THROW(args.parse(), std::invalid_argument);
    }
    
    TEST(PortWithCharacters) //Тест №4.9
    {
        char arg0[] = "vcalc";
        char arg1[] = "-p";
        char arg2[] = "123abc";
    
        char* argv[] = {arg0, arg1, arg2, nullptr};
    
        optind = 0;
        opterr = 0;
        
        cml args(3, argv);
    
        CHECK_THROW(args.parse(), std::invalid_argument);
    }
    
    TEST(UnknownOption) //Тест №4.10
    {
        char arg0[] = "vcalc";
        char arg1[] = "--unknown";
    
        char* argv[] = {arg0, arg1};
    
        optind = 0;
        opterr = 0;

        cml args(2, argv);
    
        CHECK_THROW(args.parse(), std::invalid_argument);
    }


    TEST(shortHelp) //Тест №4.11
    {
        char arg0[] = "vcalc";
        char arg1[] = "-h";
    
        char* argv[] = {arg0, arg1};
    
        optind = 0;
        opterr = 0;

        cml args(2, argv);
    
        CHECK(!args.parse());
    }
    
    TEST(longHelp) //Тест №4.12
    {
        char arg0[] = "vcalc";
        char arg1[] = "--help";
    
        char* argv[] = {arg0, arg1};
    
        optind = 0;
        opterr = 0;

        cml args(2, argv);
    
        CHECK(!args.parse());
    }
}

SUITE(TEST_LOGGING)
{

    TEST(Initialization) //Тест №5.1
    {
        std::string path = "tests/test.log";
    
        {
            Logging logger(path);
    
            auto content = read_file(path);
    
            if (!content)
            {
                CHECK(false);
                return;
            }
    
            CHECK((content.value()).find("[INFO]") != std::string::npos);
            CHECK((content.value()).find("Запуск сервера...") != std::string::npos);
        }
    }
    
    TEST(DebugMessage) //Тест №5.2
    {
        std::string path = "tests/test.log";
    
        {
            Logging logger(path);
            logger.write(Logging::Debug, "Debug message");
    
            auto content = read_file(path);
    
            if (!content)
            {
                CHECK(false);
                return;
            }
    
            CHECK((content.value()).find("[DEBUG] Debug message") != std::string::npos);
        }
    }
    
    TEST(InfoMessage) //Тест №5.3
    {
        std::string path = "tests/test.log";
    
        {
            Logging logger(path);
            logger.write(Logging::Info, "Info message");
    
            auto content = read_file(path);
    
            if (!content)
            {
                CHECK(false);
                return;
            }
    
            CHECK((content.value()).find("[INFO] Info message") != std::string::npos);
        }
    }
    
    TEST(WarningMessage)  //Тест №5.4
    {
        std::string path = "tests/test.log";
    
        {
            Logging logger(path);
            logger.write(Logging::Warn, "Warning message");
    
            auto content = read_file(path);
    
            if (!content)
            {
                CHECK(false);
                return;
            }
    
            CHECK((content.value()).find("[WARN] Warning message") != std::string::npos);
        }
    }
    
    TEST(ErrorMessage) //Тест №5.5
    {
        std::string path = "tests/test.log";
    
        {
            Logging logger(path);
            logger.write(Logging::Error, "Error message");
    
            auto content = read_file(path);
    
            if (!content)
            {
                CHECK(false);
                return;
            }
    
            CHECK((content.value()).find("[ERROR] Error message") != std::string::npos);
        }
    }
    
    TEST(FatalMessage) //Тест №5.6
    {
        std::string path = "tests/test.log";
    
        {
            Logging logger(path);
            logger.write(Logging::Fatal, "Fatal message");
    
            auto content = read_file(path);
    
            if (!content)
            {
                CHECK(false);
                return;
            }
    
            CHECK((content.value()).find("[FATAL] Fatal message") != std::string::npos);
        }
    }
}

int main()
{
    return UnitTest::RunAllTests();
}