/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** DynamicLibrary
*/

#pragma once

#include <exception>
#include <memory>
#include <string>
#include <vector>
#include <utility>

#ifdef _WIN32
    #ifndef NOMINMAX
        #define NOMINMAX
    #endif
    #include <windows.h>
#else
    #include <dlfcn.h>
#endif

namespace Utils {
    class Libso
    {
        private:
#ifdef _WIN32
            using LibraryHandle = HMODULE;
#else
            using LibraryHandle = void *;
#endif

            std::vector<LibraryHandle> _handlers;

        public:
            Libso() = default;
            ~Libso();

            int openLibso(std::string libso);

            template <typename Type>
            Type tryGetFuncFromLibso(const std::string &func) {
                if (_handlers.empty()) {
                    throw LibsoError("No shared library has been loaded");
                }

            #ifdef _WIN32
                auto symbol = GetProcAddress(_handlers.back(), func.c_str());
            #else
                auto symbol = dlsym(_handlers.back(), func.c_str());
            #endif

                if (!symbol)
                    return nullptr;

                return reinterpret_cast<Type>(symbol);
            }

            template <typename Type>
            Type getFuncFromLibso(const std::string &func) {
                Type symbol = tryGetFuncFromLibso<Type>(func);

                if (!symbol) {
                    throw LibsoError(
                        "Function " + func + " not found in shared library"
                    );
                }

                return symbol;
            }

            template <typename Type>
            Type getClass(std::string libso) {
                openLibso(libso);
                libso = std::string("create_") + libso;

                using func_t = std::unique_ptr<Type>(*)();
                func_t Func = getFuncFromLibso<func_t>(libso);

                return Func();
            }

            class LibsoError : public std::exception
            {
                private:
                    std::string _message;

                public:
                    explicit LibsoError(std::string message)
                        : _message(std::move(message)) {};

                    ~LibsoError() override = default;

                    const char *what() const noexcept override;
            };
    };
}