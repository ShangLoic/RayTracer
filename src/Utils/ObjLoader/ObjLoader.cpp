/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Parser
*/

#include "ObjLoader.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>

std::vector<std::shared_ptr<Primitive::IPrimitive>> Utils::ObjLoader::load(const std::string& path) {
    std::vector<Math::Point3D> vertices;
    std::vector<Math::Vector3D> normals;
    std::vector<std::shared_ptr<Primitive::IPrimitive>> triangles;
    Primitive::PrimitiveBuilder builder;

    std::ifstream file(path);
    if (!file.is_open())
        throw ObjError("Failed to open OBJ file: " + path);

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string type;
        iss >> type;

        if (type == "v") {
            double x, y, z;
            if (!(iss >> x >> y >> z))
                continue;
            vertices.emplace_back(x, y, z);
        }
        else if (type == "vn") {
            double x, y, z;
            if (!(iss >> x >> y >> z))
                continue;
            normals.emplace_back(x, y, z);
        }
        else if (type == "f") {
            std::vector<std::array<int, 3>> faceVertices;
            std::string token;
            
            while (iss >> token) {
                std::array<int, 3> indices = {-1, -1, -1};
                size_t slash1 = token.find('/');
                size_t slash2 = token.rfind('/');

                try {
                    indices[0] = std::stoi(token.substr(0, slash1)) - 1;
                    if (slash1 != std::string::npos) {
                        if (slash2 > slash1 + 1)
                            indices[1] = std::stoi(token.substr(slash1 + 1, slash2 - slash1 - 1)) - 1;
                        if (slash2 != std::string::npos && slash2 + 1 < token.size())
                            indices[2] = std::stoi(token.substr(slash2 + 1)) - 1;
                    }
                    faceVertices.push_back(indices);
                } catch (...) {
                    continue;
                }
            }

            if (faceVertices.size() >= 3) {
                for (size_t i = 1; i < faceVertices.size() - 1; ++i) {
                    const auto& v0 = faceVertices[0];
                    const auto& v1 = faceVertices[i];
                    const auto& v2 = faceVertices[i + 1];

                    Math::Vector3D normal;
                    if (v0[2] != -1 && v1[2] != -1 && v2[2] != -1) {
                        if (normals.size() > (size_t)v0[2] && normals.size() > (size_t)v1[2] && normals.size() > (size_t)v2[2])
                            normal = (normals[v0[2]] + normals[v1[2]] + normals[v2[2]]).normalize();
                    } else {
                        Math::Vector3D edge1 = vertices[v1[0]] - vertices[v0[0]];
                        Math::Vector3D edge2 = vertices[v2[0]] - vertices[v0[0]];
                        normal = edge1.cross(edge2).normalize();
                    }
                    triangles.emplace_back(
                        builder.setvs(vertices[v0[0]], vertices[v1[0]], vertices[v2[0]])
                        .setNormal(normal)
                        .setName("Triangle")
                        .setColor(WHITE)
                        .build("Triangle")
                    );
                }
            }
        }
    }

    if (triangles.empty()) {
        throw ObjError("No valid triangles found in OBJ file");
    }

    return triangles;
}