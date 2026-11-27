/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** main
*/

#include "CoreManager.hpp"
#include "Utils/Error/Error.hpp"
#include "Utils/Writer/Writer.hpp"

#include "Primitives/Plugins/Sphere/Sphere.hpp"
#include "Primitives/Plugins/Plane/Plane.hpp"
#include "Light/Plugins/DirectionalLight/DirectionalLight.hpp"
#include "Primitives/Plugins/Cone/Cone.hpp"
#include "Light/Plugins/AmbientLight/AmbientLight.hpp"

#include <array>

// int main(int argc, char *argv[])
// {
//     try {
//         std::vector<std::string> av;
//         for (int i = 0; i < argc; i++) {
//             std::string flag(argv[i]);
//             av.emplace_back(argv[i]);
//         }
//         Core core(argc, av);
//         core.run();
//     } catch (const std::exception &e) {
//         std::cerr << e.what() << std::endl;
//         return 84;
//     }
// }

int main(int argc, char *argv[])
{
    std::cerr << "[DEBUG] Entering main" << std::endl;

    try {
        std::vector<std::string> av;

        for (int i = 0; i < argc; i++) {
            std::string flag(argv[i]);
            av.emplace_back(argv[i]);
        }

        std::cerr << "[DEBUG] Before Core construction" << std::endl;

        Core core(argc, av);

        std::cerr << "[DEBUG] Core constructed successfully" << std::endl;
        std::cerr << "[DEBUG] Before Core::run()" << std::endl;

        core.run();

        std::cerr << "[DEBUG] Core::run() completed" << std::endl;
    } catch (const std::exception &e) {
        std::cerr << "[ERROR] Exception caught: " << e.what() << std::endl;
        return 84;
    }

    std::cerr << "[DEBUG] Leaving main" << std::endl;
    return 0;
}