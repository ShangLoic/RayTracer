/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Factory
*/

#include "Factory.hpp"
#include <stdexcept>

namespace
{
    bool isPluginFile(const std::filesystem::path &path)
    {
#ifdef _WIN32
        return path.extension() == ".dll";
#else
        return path.extension() == ".so";
#endif
    }

    std::filesystem::path executableDirectory()
    {
#ifdef _WIN32
        std::vector<wchar_t> buffer(32768);

        DWORD length = GetModuleFileNameW(
            nullptr,
            buffer.data(),
            static_cast<DWORD>(buffer.size())
        );

        if (length == 0 || length >= buffer.size())
            throw std::runtime_error("Failed to retrieve executable path");

        return std::filesystem::path(
            std::wstring(buffer.data(), length)
        ).parent_path();
#else
        return std::filesystem::read_symlink("/proc/self/exe").parent_path();
#endif
    }
}

#ifdef _WIN32
    #ifndef NOMINMAX
        #define NOMINMAX
    #endif
    #include <windows.h>
#endif

Factory::Factory() {
    // std::cerr << "[DEBUG] Factory constructor started" << std::endl;

    // std::cerr << "[DEBUG] Loading lights" << std::endl;
    loadLights();
    // std::cerr << "[DEBUG] Lights loaded" << std::endl;

    // std::cerr << "[DEBUG] Loading primitives" << std::endl;
    loadPrimitives();
    // std::cerr << "[DEBUG] Primitives loaded" << std::endl;

    // std::cerr << "[DEBUG] Loading scenes" << std::endl;
    loadScenes();
    // std::cerr << "[DEBUG] Scenes loaded" << std::endl;

    // std::cerr << "[DEBUG] Factory constructor completed" << std::endl;
}

std::unique_ptr<Primitive::IPrimitive> Factory::createPrimitive(const std::string& name) {
    return create<Primitive::IPrimitive>(name, _primitivesCreator);
}

std::unique_ptr<Light::ILight> Factory::createLight(const std::string& name) {
    return create<Light::ILight>(name, _lightsCreator);
}

std::unique_ptr<IScene> Factory::createScene(const std::string& name) {
    return create<IScene>(name, _scenesCreator);
}

void Factory::loadPrimitives()
{
    std::filesystem::path myPath =
    executableDirectory() / "plugins" / "primitives";

    try {
        for (const auto& entry : std::filesystem::directory_iterator(myPath)) {
            std::filesystem::path pluginPath = entry.path();

            if (!entry.is_regular_file() || !isPluginFile(pluginPath))
                continue;

            std::string pluginName = pluginPath.stem().string();

            _libso.openLibso(pluginPath.string());

            std::string creator = "create_" + pluginName;

            using func_t = Primitive::IPrimitive *(*)();
            func_t Func = _libso.tryGetFuncFromLibso<func_t>(creator);

            if (!Func)
                continue;

            _primitivesCreator[pluginName] = Func;
        }
    } catch (const std::exception &e) {
        std::cout << e.what() << std::endl;
        throw Utils::Error(Utils::ErrorType::UNKNOWN);
    }
}



void Factory::loadLights()
{
    std::filesystem::path myPath =
        executableDirectory() / "plugins" / "lights";

    try {
        for (const auto& entry : std::filesystem::directory_iterator(myPath)) {
            std::filesystem::path pluginPath = entry.path();

            if (!entry.is_regular_file() || !isPluginFile(pluginPath))
                continue;

            std::string pluginName = pluginPath.stem().string();

            _libso.openLibso(pluginPath.string());

            std::string creator = "create_" + pluginName;

            using func_t = Light::ILight *(*)();
            func_t Func = _libso.tryGetFuncFromLibso<func_t>(creator);

            if (!Func)
                continue;

            _lightsCreator[pluginName] = Func;
        }
    } catch (const std::exception &e) {
        std::cout << e.what() << std::endl;
        throw Utils::Error(Utils::ErrorType::UNKNOWN);
    }
}

void Factory::loadScenes()
{
    std::filesystem::path myPath =
        executableDirectory() / "plugins" / "scenes";

    try {
        for (const auto& entry :
            std::filesystem::directory_iterator(myPath)) {

            std::filesystem::path pluginPath = entry.path();

            if (!entry.is_regular_file() ||
                !isPluginFile(pluginPath)) {
                continue;
            }

            std::string pluginName = pluginPath.stem().string();

            try {
                _libso.openLibso(pluginPath.string());

                std::string creator = "create_" + pluginName;

                using func_t = IScene *(*)();

                func_t Func =
                    _libso.tryGetFuncFromLibso<func_t>(creator);

                if (!Func) {
                    continue;
                }

                _scenesCreator[pluginName] = Func;

                // std::cout << "[INFO] Scene plugin loaded: "
                    // << pluginName << std::endl;

            } catch (const Utils::Libso::LibsoError& e) {
                std::cerr << "[WARNING] Skipping library: "
                    << pluginPath.filename().string()
                    << " (" << e.what() << ")"
                    << std::endl;
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "[ERROR] Failed to scan scene plugins: "
            << e.what() << std::endl;

        throw Utils::Error(Utils::ErrorType::UNKNOWN);
    }
}