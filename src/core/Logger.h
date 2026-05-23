#pragma once

#include <memory>
#include <iostream>

namespace Hexacore {
    class Logger {
    public:
        static void Init();
        
        template<typename... Args>
        static void Info(Args... args) {
            std::cout << "[INFO] ";
            (std::cout << ... << args);
            std::cout << std::endl;
        }

        template<typename... Args>
        static void Error(Args... args) {
            std::cerr << "[ERROR] ";
            (std::cerr << ... << args);
            std::cerr << std::endl;
       }
    };
}

#define HEXA_CORE_INFO(...) ::Hexacore::Logger::Info(__VA_ARGS__)
#define HEXA_CORE_ERROR(...) ::Hexacore::Logger::Error(__VA_ARGS__)
