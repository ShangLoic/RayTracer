/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Parser
*/

#include "Parser.hpp"
#include <stdexcept>

Utils::Parser::ErrorParser::ErrorParser(ErrorType type) : Error(type) {

}

Utils::Parser::ErrorParser::~ErrorParser() {

}

Math::Point3D Utils::Parser::fillOrigin(const libconfig::Setting &setting)
{
    Math::Point3D origin(
            static_cast<int>(setting["origin"]["x"]),
            static_cast<int>(setting["origin"]["y"]),
            static_cast<int>(setting["origin"]["z"])
    );
    return origin;
}

Color Utils::Parser::fillColor(const libconfig::Setting &setting)
{
    Color color(
            static_cast<int>(setting["color"]["r"]),
            static_cast<int>(setting["color"]["g"]),
            static_cast<int>(setting["color"]["b"])
    );
    return color;
}

Math::Vector3D Utils::Parser::fillVector(const libconfig::Setting &setting, const char* name, const char* point)
{
    Math::Vector3D vector(
            setting[name][point]["x"],
            setting[name][point]["y"],
            setting[name][point]["z"]
    );
    return vector;
}

Math::Point3D Utils::Parser::fillOriginTriangle(const libconfig::Setting &setting, const char* name, const char* point)
{
    Math::Point3D origin(
            static_cast<int>(setting[name][point]["x"]),
            static_cast<int>(setting[name][point]["y"]),
            static_cast<int>(setting[name][point]["z"])
    );
    return origin;
}

void Utils::Parser::fillCamera(libconfig::Config *cfg)
{
    const libconfig::Setting &camera = cfg->lookup("camera");


    std::pair<int, int> resolution = {
            camera["resolution"]["width"],
            camera["resolution"]["height"]
    };

    Math::Point3D origin(
            camera["origin"]["x"],
            camera["origin"]["y"],
            camera["origin"]["z"]
    );
    double camera_fov = camera["fieldOfView"];

    Math::Vector3D u = fillVector(camera, "vector", "x");
    Math::Vector3D v = fillVector(camera, "vector", "y");
    Math::Vector3D w = fillVector(camera, "vector", "z");


    _camera = RayTracer::Camera(origin, resolution, camera_fov, u, v, w);
}

void Utils::Parser::fillPlane(libconfig::Setting &planes, std::string type)
{
    for (int i = 0; i < planes.getLength(); i++) {
        const auto &plane = planes[i];
        Primitive::PrimitiveBuilder builder;
        int position = plane["position"];
        std::string axis = plane["axis"];
        if (!axis.compare("X")) {
            Math::Point3D origin(position, 0, 0);
            builder.setOrigin(origin);
            Math::Vector3D u(0, 0, 1);
            Math::Vector3D v(0, 1, 0);
            Math::Vector3D w(0, 0, 0);
            builder.setVectorU(u).setVectorV(v).setVectorW(w);
        } else if (!axis.compare("Y")) {
            Math::Point3D origin(0, position, 0);
            builder.setOrigin(origin);
            Math::Vector3D u(1, 0, 0);
            Math::Vector3D v(0, 0, 1);
            Math::Vector3D w(0, 0, 0);
            builder.setVectorU(u).setVectorV(v).setVectorW(w);
        } else if (!axis.compare("Z")) {
            Math::Point3D origin(0, 0, position);
            builder.setOrigin(origin);
            Math::Vector3D u(1, 0, 0);
            Math::Vector3D v(0, 1, 0);
            Math::Vector3D w(0, 0, 0);
            builder.setVectorU(u).setVectorV(v).setVectorW(w);
        }
        if (plane.exists("color")) {
            Color color = fillColor(plane);
            builder.setColor(color);
        }
        if (plane.exists("transparency")) {
            float transparency = plane["transparency"];
            builder.setTransparency(transparency);
        }
        builder.setName(type);
        if (!type.compare("Disk"))
            builder.setRadius(plane["radius"]);

        std::shared_ptr<Primitive::IPrimitive> a = builder.build(type);
        _primitives.emplace_back(a);
    }
}


void Utils::Parser::fillTriangle(libconfig::Setting &triangles)
{
    for (int i = 0; i < triangles.getLength(); i++) {
        const auto &triangle = triangles[i];
        Primitive::PrimitiveBuilder builder;

        Math::Point3D v0 = fillOriginTriangle(triangle, "origin", "x");
        Math::Point3D v1 = fillOriginTriangle(triangle, "origin", "y");
        Math::Point3D v2 = fillOriginTriangle(triangle, "origin", "z");

        builder.setvs(v0, v1, v2);
        int nx = triangle["normal"]["x"];
        int ny = triangle["normal"]["y"];
        int nz = triangle["normal"]["z"];
        Math::Vector3D normal(nx, ny, nz);
        builder.setNormal(normal);
        if (triangle.exists("color")) {
            Color color = fillColor(triangle);
            builder.setColor(color);
        }
        if (triangle.exists("transparency")) {
            float transparency = triangle["transparency"];
            builder.setTransparency(transparency);
        }
        if (triangle.exists("rotation")) {
            int vectorx = triangle["vector"]["x"];
            int vectory = triangle["vector"]["y"];
            int vectorz = triangle["vector"]["z"];
            Math::Vector3D u(vectorx, 0, 0);
            Math::Vector3D v(0, vectory, 0);
            Math::Vector3D w(0, 0, vectorz);
            builder.setVectorU(u).setVectorV(v).setVectorW(w);
        }
        builder.setName("Triangle");
        std::shared_ptr<Primitive::IPrimitive> a = builder.build("Triangle");
        _primitives.emplace_back(a);
    }
}

void Utils::Parser::fillConeOrCylinder(libconfig::Setting &cones, std::string type)
{
    for (int i = 0; i < cones.getLength(); i++) {
        const auto &cone = cones[i];
        Primitive::PrimitiveBuilder builder;
        Math::Point3D origin = fillOrigin(cone);
        builder.setOrigin(origin);
        int radius = cone["r"];
        builder.setRadius(radius);
        int height = cone["h"];
        builder.setHeight(height);
        Math::Vector3D u(radius, 0, 0);
        Math::Vector3D v(0, 0, radius);
        Math::Vector3D w(0, 0, height * 2);
        builder.setVectorU(u).setVectorV(v).setVectorW(w);
        if (cone.exists("color")) {
            Color color = fillColor(cone);
            builder.setColor(color);
        }
        if (cone.exists("transparency")) {
            float transparency = cone["transparency"];
            builder.setTransparency(transparency);
        }
        builder.setName(type);
        if (cone.exists("rotation")) {
            Math::Rotation3D rotation(
                cone["rotation"]["x"],
                cone["rotation"]["y"],
                cone["rotation"]["z"]
            );
            builder.rotate(rotation);
        }
        std::shared_ptr<Primitive::IPrimitive> a = builder.build(type);
        _primitives.emplace_back(a);
    }
}
void Utils::Parser::fillSphere(libconfig::Setting &spheres)
{
    for (int i = 0; i < spheres.getLength(); i++) {
        const auto &sphere = spheres[i];
        Primitive::PrimitiveBuilder builder;
        Math::Point3D origin = fillOrigin(sphere);
        builder.setOrigin(origin);
        int radius = sphere["r"];
        builder.setRadius(radius);
        if (sphere.exists("color")) {
            Color color = fillColor(sphere);
            builder.setColor(color);
        }
        if (sphere.exists("transparency")) {
            float transparency = sphere["transparency"];
            builder.setTransparency(transparency);
        }
        if (sphere.exists("rotation")) {
            int vectorx = sphere["vector"]["x"];
            int vectory = sphere["vector"]["y"];
            int vectorz = sphere["vector"]["z"];
            Math::Vector3D u(vectorx, 0, 0);
            Math::Vector3D v(0, vectory, 0);
            Math::Vector3D w(0, 0, vectorz);
            builder.setVectorU(u).setVectorV(v).setVectorW(w);
        }
        if (sphere.exists("name")) {
            builder.setName(sphere["name"]);
        }
        std::shared_ptr<Primitive::IPrimitive> a = builder.build("Sphere");
        _primitives.emplace_back(a);
    }
}

void Utils::Parser::initPrimitives(libconfig::Config *cfg)
{
    const libconfig::Setting &root = cfg->getRoot();
    const libconfig::Setting &primitives = root["primitives"];

    if (primitives.exists("sphere"))
        fillSphere(primitives["sphere"]);
    if (primitives.exists("plane"))
        fillPlane(primitives["plane"], "Plane");
    if (primitives.exists("disk"))
        fillPlane(primitives["disk"], "Disk");
    if (primitives.exists("cone"))
        fillConeOrCylinder(primitives["cone"], "Cone");
    if (primitives.exists("cylinder"))
        fillConeOrCylinder(primitives["cylinder"], "Cylinder");
    if (primitives.exists("doublecone"))
        fillConeOrCylinder(primitives["doublecone"], "DoubleCone");
    if (primitives.exists("infinitecone"))
        fillConeOrCylinder(primitives["infinitecone"], "InfiniteCone");
    if (primitives.exists("infinitecylinder"))
        fillConeOrCylinder(primitives["infinitecylinder"], "InfiniteCylinder");
    if (primitives.exists("infinitedoublecone"))
        fillConeOrCylinder(primitives["infinitedoublecone"], "InfiniteDoubleCone");
    if (primitives.exists("triangle"))
        fillTriangle(primitives["triangle"]);

}

void Utils::Parser::fillLights(libconfig::Setting &lights, std::string type)
{
    for (int i = 0; i < lights.getLength(); i++) {
        const auto &light = lights[i];
        Light::LightBuilder builder;

        float intensity = light["intensity"];
        builder.setIntensity(intensity);

        if (light.exists("origin")) {
            Math::Point3D origin = fillOrigin(light);
            builder.setOrigin(origin);
        }
        if (light.exists("color")) {
            Color color = fillColor(light);
            builder.setColor(color);
        }
        if (light.exists("direction")) {
            int x = light["direction"]["x"];
            int y = light["direction"]["y"];
            int z = light["direction"]["z"];
            Math::Vector3D direction(x, y, z);
            builder.setVector(direction);
        }

        std::shared_ptr<Light::ILight> a = builder.build(type);
        _lights.emplace_back(a);
    }
}


void Utils::Parser::initLights(libconfig::Config *cfg)
{
    const libconfig::Setting &root = cfg->getRoot();
    const libconfig::Setting &lights = root["lights"];

    if (lights.exists("ambientlight"))
        fillLights(lights["ambientlight"], "AmbientLight");
    if (lights.exists("pointlight"))
        fillLights(lights["pointlight"], "PointLight");
    if (lights.exists("directionallight"))
        fillLights(lights["directionallight"], "DirectionalLight");

}

void Utils::Parser::fillObj(libconfig::Setting &objects)
{
    for (int i = 0; i < objects.getLength(); i++) {
        const auto &object = objects[i];

        std::string objectPath;

        if (!object.lookupValue("path", objectPath)) {
            std::cerr << "Erreur : champ 'path' invalide dans un objet."
                      << std::endl;
            continue;
        }

        std::filesystem::path resolvedPath = resolvePath(objectPath);

        std::vector<std::shared_ptr<Primitive::IPrimitive>> obj =
            Utils::ObjLoader::load(resolvedPath.string());

        _primitives.insert(_primitives.end(), obj.begin(), obj.end());
    }
}

void Utils::Parser::initobj(libconfig::Config *cfg)
{
    const libconfig::Setting &root = cfg->getRoot();
    const libconfig::Setting &objects = root["objects"];

    if (objects.exists("obj"))
        fillObj(objects["obj"]);
}

// void Utils::Parser::fillOtherScene(libconfig::Setting &scenes)
// {
//     for (int i = 0; i < scenes.getLength(); i++) {
//         const auto &scene = scenes[i];
//         if (!scene.exists("path"))
//             return;

//         std::string path;
//         if (!scene.lookupValue("path", path)) {
//             std::cerr << "Erreur : champ 'path' invalide dans une scène." << std::endl;
//             return;
//         }

//         auto oldPrimitives = _primitives;
//         auto oldLights = _lights;
//         auto oldCamera = _camera;
//         openfile(path);

//         if (scene.exists("origin")) {
//             Math::Point3D originOffset(0, 0, 0);
//             if (scene.exists("origin")) {
//                 originOffset = fillOrigin(scene);
//             }

//             for (auto& primitive : _primitives) {
//                 if (primitive != nullptr) {
//                     primitive->setOrigin((primitive->getOrigin() + originOffset));
//                 }
//             }
//             for (auto& light : _lights) {
//                 light->setVector(light->getVector());
//             }
//             Math::Point3D newCamOrigin = _camera.getOrigin() + originOffset;
//             _camera.setOrigin(newCamOrigin);
//         }
//         _primitives.insert(_primitives.begin(), oldPrimitives.begin(), oldPrimitives.end());
//         _lights.insert(_lights.begin(), oldLights.begin(), oldLights.end());
//     }
// }

void Utils::Parser::fillOtherScene(libconfig::Setting &scenes)
{
    for (int i = 0; i < scenes.getLength(); i++) {
        const auto &scene = scenes[i];
        if (!scene.exists("path"))
            return;

        std::string path;
        if (!scene.lookupValue("path", path)) {
            std::cerr << "Erreur : champ 'path' invalide dans une scène." << std::endl;
            return;
        }
        openfile(path);
    }
}

void Utils::Parser::initOtherScene(libconfig::Config *cfg)
{
    const libconfig::Setting &root = cfg->getRoot();


    if (!root.exists("scenes"))
        return;
    const libconfig::Setting &scenes = root["scenes"];

    if (scenes.exists("scene")) {
        fillOtherScene(scenes["scene"]);
    }
}

RayTracer::Camera Utils::Parser::getCamera()
{
    return _camera;
}

std::vector<std::shared_ptr<Primitive::IPrimitive>> Utils::Parser::getPrimitives()
{
    return _primitives;
}

std::vector<std::shared_ptr<Light::ILight>> Utils::Parser::getLights()
{
    return _lights;
}

std::filesystem::path Utils::Parser::resolvePath(const std::string &path)
{
    namespace fs = std::filesystem;

    fs::path inputPath(path);

    if (inputPath.is_absolute())
        return inputPath;

    fs::path workingDirectoryPath = fs::current_path() / inputPath;

    if (fs::exists(workingDirectoryPath))
        return fs::weakly_canonical(workingDirectoryPath);

    if (!_currentConfigPath.empty()) {
        fs::path configDirectory = _currentConfigPath.parent_path();
        fs::path configRelativePath = configDirectory / inputPath;

        if (fs::exists(configRelativePath))
            return fs::weakly_canonical(configRelativePath);

        fs::path ancestor = configDirectory.parent_path();

        while (!ancestor.empty()) {
            fs::path candidate = ancestor / inputPath;

            if (fs::exists(candidate))
                return fs::weakly_canonical(candidate);

            fs::path parent = ancestor.parent_path();

            if (parent == ancestor)
                break;

            ancestor = parent;
        }
    }

    return workingDirectoryPath;
}

void Utils::Parser::openfile(std::string fileName)
{
    namespace fs = std::filesystem;

    fs::path resolvedConfigPath = resolvePath(fileName);

    fs::path previousConfigPath = _currentConfigPath;
    _currentConfigPath = resolvedConfigPath;

    struct ConfigPathGuard {
        fs::path &currentPath;
        fs::path previousPath;

        ~ConfigPathGuard()
        {
            currentPath = previousPath;
        }
    };

    ConfigPathGuard guard{_currentConfigPath, previousConfigPath};

    libconfig::Config cfg;
    cfg.readFile(resolvedConfigPath.string().c_str());

    const libconfig::Setting &root = cfg.getRoot();

    // Debug éventuel...

    // fillCamera(&cfg);
    // initLights(&cfg);
    // initPrimitives(&cfg);
    // initobj(&cfg);
    // initOtherScene(&cfg);
    // std::cerr << "[DEBUG][Parser] Before fillCamera" << std::endl;
    fillCamera(&cfg);
    // std::cerr << "[DEBUG][Parser] After fillCamera" << std::endl;

    // std::cerr << "[DEBUG][Parser] Before initLights" << std::endl;
    initLights(&cfg);
    // std::cerr << "[DEBUG][Parser] After initLights" << std::endl;

    // std::cerr << "[DEBUG][Parser] Before initPrimitives" << std::endl;
    initPrimitives(&cfg);
    // std::cerr << "[DEBUG][Parser] After initPrimitives" << std::endl;

    // std::cerr << "[DEBUG][Parser] Before initobj" << std::endl;
    initobj(&cfg);
    // std::cerr << "[DEBUG][Parser] After initobj" << std::endl;

    // std::cerr << "[DEBUG][Parser] Before initOtherScene" << std::endl;
    initOtherScene(&cfg);
    // std::cerr << "[DEBUG][Parser] After initOtherScene" << std::endl;
}