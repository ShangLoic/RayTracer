/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** DynamicLibrary
*/

#include "Libso.hpp"

#ifdef _WIN32
    #include <string>
#else
    #include <dlfcn.h>
#endif

const char *Utils::Libso::LibsoError::what() const noexcept {
    return _message.c_str();
}

Utils::Libso::~Libso() {
    while (!_handlers.empty()) {
#ifdef _WIN32
        if (_handlers.back())
            FreeLibrary(_handlers.back());
#else
        if (_handlers.back())
            dlclose(_handlers.back());
#endif
        _handlers.pop_back();
    }
}

int Utils::Libso::openLibso(std::string libso)
{
#ifdef _WIN32
    LibraryHandle handle = LoadLibraryA(libso.c_str());

    if (!handle) {
        DWORD errorCode = GetLastError();

        throw LibsoError(
            "Failed to load library: " + libso +
            " (Windows error: " + std::to_string(errorCode) + ")"
        );
    }
#else
    dlerror();

    LibraryHandle handle = dlopen(libso.c_str(), RTLD_LAZY);

    if (!handle) {
        const char *error = dlerror();

        throw LibsoError(
            error ? std::string(error) : "Failed to load library: " + libso
        );
    }
#endif

    _handlers.push_back(handle);
    return 0;
}