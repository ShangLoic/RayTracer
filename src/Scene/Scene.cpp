/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Scene
*/

#include "Scene.hpp"
#include "Utils/Platform/Platform.hpp"

namespace {
    constexpr double RAYTRACER_PI = 3.14159265358979323846;
}

Scene::Scene() {
    _graph = std::make_unique<BVHNode>();
}

Scene::~Scene() {
    interruptThreads();
}

void Scene::setCamera(RayTracer::Camera camera) {
    _camera = camera;
}

RayTracer::Camera Scene::getCamera() const {
    return _camera;
}

void Scene::setLights(std::vector<std::shared_ptr<Light::ILight>> lights) {
    _lights = std::move(lights);
}

std::vector<std::shared_ptr<Light::ILight>> Scene::getLights() const {
    return _lights;
}

void Scene::setPrimitives(std::vector<std::shared_ptr<Primitive::IPrimitive>> primitives) {
    _primitives = std::move(primitives);
}

std::vector<std::shared_ptr<Primitive::IPrimitive>> Scene::getPrimitives() const {
    return _primitives;
}

void Scene::addLights(std::shared_ptr<Light::ILight> light) {
    _lights.push_back(light);
}

void Scene::addPrimitives(std::shared_ptr<Primitive::IPrimitive> primitive) {
    _primitives.push_back(primitive);
}

void Scene::setMode(Mode mode)
{
    _mode = mode;
}

void Scene::setASA(ASA asa)
{
    _asa = asa;
}

// int Scene::rayToPrimitiveBehind(RayTracer::Ray ray, int primitive)
// {
//     if (_primitives.empty())
//         return -1;

//     int closest = -1;
//     double closestDistance = std::numeric_limits<double>::infinity();
//     for (size_t i = 0; i < _primitives.size(); i++) {
//         if (!_primitives[i])
//             continue;

//         DataHits hitData = _primitives[i]->hits(ray);
//         double distance = std::get<0>(hitData);

//         if (distance < 0)
//             continue;

//         if (distance < closestDistance && primitive != i) {
//             closestDistance = distance;
//             closest = i;
//         }
//     }
//     return closest;
// }


std::shared_ptr<Primitive::IPrimitive> Scene::rayToPrimitiveBVH(RayTracer::Ray ray, std::weak_ptr<Primitive::IPrimitive> prim) {
    if (!_graph)
        return nullptr;
    if (!_graph->getBBox().hit(ray))
        return nullptr;

    std::shared_ptr<Primitive::IPrimitive> closestPrimitive = nullptr;
    double closestDistance = std::numeric_limits<double>::infinity();
    std::stack<BVHNode*> nodesToVisit;
    nodesToVisit.push(_graph.get());

    while (!nodesToVisit.empty()) {
        BVHNode* current = nodesToVisit.top();
        nodesToVisit.pop();
        if (!current || !current->getBBox().hit(ray))
            continue;
        if (current->isLeaf()) {
            const auto& nodePrimitives = current->getPrimitives();
            for (const auto& primitive : nodePrimitives) {
                if (!primitive)
                    continue;

                DataHits hitData = primitive->hits(ray);
                double distance = std::get<0>(hitData);
                
                if (distance > 0 && distance < closestDistance) {
                    if ((prim.lock() && primitive != prim.lock()) || !prim.lock()) {
                        closestDistance = distance;
                        closestPrimitive = primitive;
                    } else
                        continue;
                }
            }
        } else {
            BVHNode* left = current->getLeft();
            BVHNode* right = current->getRight();

            if (left && right) {
                Math::Point3D rayOrigin = ray.getOrigin();
                Math::Point3D leftCenter = {
                    left->getBBox().getMin().getX() + left->getBBox().getMax().getX(),
                    left->getBBox().getMin().getY() + left->getBBox().getMax().getY(),
                    left->getBBox().getMin().getZ() + left->getBBox().getMax().getZ(),

                };
                leftCenter *= 0.5;
                Math::Point3D rightCenter = {
                    right->getBBox().getMin().getX() + right->getBBox().getMax().getX(),
                    right->getBBox().getMin().getY() + right->getBBox().getMax().getY(),
                    right->getBBox().getMin().getZ() + right->getBBox().getMax().getZ(),

                };
                rightCenter *= 0.5;

                double distLeft = (leftCenter - rayOrigin).length();
                double distRight = (rightCenter - rayOrigin).length();

                if (distLeft > distRight) {
                    nodesToVisit.push(left);
                    nodesToVisit.push(right);
                } else {
                    nodesToVisit.push(right);
                    nodesToVisit.push(left);
                }
            } else {
                if (right)
                    nodesToVisit.push(right);
                if (left)
                    nodesToVisit.push(left);
            }
        }
    }
    return closestPrimitive;
}

Color Scene::handleTransparency(std::weak_ptr<Primitive::IPrimitive> prim, DataHits dataHit, RayTracer::Ray ray)
{
    double transparency = prim.lock()->getTransparency();
    std::weak_ptr<Primitive::IPrimitive> behindPrim;
    float alpha = 1.0f - transparency;
    Color surface = prim.lock()->getColor().normalize();
    Color behind(0, 0, 0);

    if (transparency > 0) {
        RayTracer::Ray r(std::get<1>(dataHit) + ray.getVector() * EPSILON, ray.getVector());
        behindPrim = rayToPrimitiveBVH(r, prim);
        if (behindPrim.lock()) {
            DataHits behindHit = behindPrim.lock()->hits(r);
            behind = calculateColor(behindPrim, behindHit, r).normalize();
        } else {
            behind = BLACK;
        }
    }

    Color pixel;
    pixel.setRed(surface.getRed() * alpha + behind.getRed() * transparency);
    pixel.setGreen(surface.getGreen() * alpha + behind.getGreen() * transparency);
    pixel.setBlue(surface.getBlue() * alpha + behind.getBlue() * transparency);

    return pixel;
}

Color Scene::calculateColor(std::weak_ptr<Primitive::IPrimitive> prim, DataHits dataHit, RayTracer::Ray ray)
{
    Color surface;

    double transparency = prim.lock()->getTransparency();
    if (transparency > 0) {
        surface = handleTransparency(prim, dataHit, ray);
    } else {
        surface = prim.lock()->getColor().normalize();
    }

    if (_lights.empty())
        return surface.unnormalize();

    std::vector<Color> lightContributions;
    Color pixel(0, 0, 0);

    for (int i = 0; i < _lights.size(); i++) {
        lightContributions.push_back(_lights[i]->calculateColor(dataHit, _graph));
    }

    for (int i = 0; i < lightContributions.size(); i++) {
        pixel.setRed(pixel.getRed() + lightContributions[i].getRed() * surface.getRed());
        pixel.setGreen(pixel.getGreen() + lightContributions[i].getGreen() * surface.getGreen());
        pixel.setBlue(pixel.getBlue() + lightContributions[i].getBlue() * surface.getBlue());
    }
    return pixel.unnormalize();
}

void Scene::calculatePixelGraphical(int width, int height, int start) {
    DataHits fst_hitted;
    Color pixel = Color(0, 0, 255);
    std::shared_ptr<Primitive::IPrimitive> closest;
    size_t max = _graphic.getGrid().size();
    std::pair<int, int> pos;
    const auto& grid = _graphic.getGrid();

    for (size_t index = start; index < max && _threadsRunning; index += THREAD_NUMBER) {
        pos = grid[index];
        double u = static_cast<double>(pos.second) / (width - 1);
        double v = static_cast<double>(pos.first) / (height - 1);
        RayTracer::Ray r = _camera.ray(u, v);

        closest = rayToPrimitiveBVH(r, std::weak_ptr<Primitive::IPrimitive>());
        if (!closest) {
            pixel = BLACK;
        } else {
            fst_hitted = closest.get()->hits(r);
            pixel = calculateColor(closest, fst_hitted, r);
        }
        _graphic.setPixelToImage(std::make_pair(abs(pos.first - height + 1), pos.second), pixel);
    }
}

void Scene::calculatePixelGraphicalASA(int width, int height, int start)
{
    DataHits fst_hitted;
    Color pixel = Color(0, 0, 255);
    std::shared_ptr<Primitive::IPrimitive> closest;
    size_t max = _graphic.getGrid().size();
    std::pair<int, int> pos;
    const auto& grid = _graphic.getGrid();

    const int min_samples = 2;
    const int max_samples = 8;
    const double threshold = 0.8;

    for (size_t index = start; index < max && _threadsRunning; index += THREAD_NUMBER) {
        pos = grid[index];
        Color finalColor(0, 0, 0);
        std::vector<Color> samples;

        for (int s = 0; s < min_samples; s++) {
            double u = (static_cast<double>(pos.second) + rand() / (RAND_MAX + 1.0)) / (width - 1);
            double v = (static_cast<double>(pos.first) + rand() / (RAND_MAX + 1.0)) / (height - 1);
            RayTracer::Ray r = _camera.ray(u, v);
            closest = rayToPrimitiveBVH(r, std::weak_ptr<Primitive::IPrimitive>());
            if (!closest) {
                samples.push_back(BLACK);
            } else {
                fst_hitted = closest->hits(r);
                samples.push_back(calculateColor(closest, fst_hitted, r));
            }
        }
        double variance = computeColorVariance(samples);
        int total_samples = min_samples;
        if (variance > threshold) {
            total_samples = max_samples;
            for (int s = min_samples; s < total_samples; s++) {
                double u = (static_cast<double>(pos.second) + rand() / (RAND_MAX + 1.0)) / (width - 1);
                double v = (static_cast<double>(pos.first) + rand() / (RAND_MAX + 1.0)) / (height - 1);
                RayTracer::Ray r = _camera.ray(u, v);
                closest = rayToPrimitiveBVH(r, std::weak_ptr<Primitive::IPrimitive>());
                if (!closest) {
                    samples.push_back(BLACK);
                } else {
                    fst_hitted = closest->hits(r);
                    samples.push_back(calculateColor(closest, fst_hitted, r));
                }
            }
        }
        for (const auto& sample : samples) {
            finalColor = finalColor + sample;
        }
        pixel = finalColor / total_samples;
        _graphic.setPixelToImage(std::make_pair(abs(pos.first - height + 1), pos.second), pixel);
    }
}

double Scene::computeColorVariance(const std::vector<Color>& samples) {
    if (samples.size() < 2) return 0.0;

    Color mean(0, 0, 0);
    for (const auto& sample : samples) {
        mean = mean + sample;
    }
    mean = mean / samples.size();

    double variance = 0.0;
    for (const auto& sample : samples) {
        double diffR = (sample.getRed() - mean.getRed()) / 255.0;
        double diffG = (sample.getGreen() - mean.getGreen()) / 255.0;
        double diffB = (sample.getBlue() - mean.getBlue()) / 255.0;
        variance += (diffR * diffR + diffG * diffG + diffB * diffB);
    }
    variance /= samples.size();

    return variance;
}

void Scene::calculatePixelPPM(int width, int height, int id) {
    std::shared_ptr<Primitive::IPrimitive> closest;
    DataHits fst_hitted;
    Color pixel = Color(0, 0, 0);
    int part = (height / THREAD_NUMBER);
    int start = part * (id + 1);

    for (int y = start - 1; y >= start - part && _threadsRunning; y--) {
        for (int x = 0; x < width; x++) {
            double u = static_cast<double>(x) / (width - 1);
            double v = static_cast<double>(y) / (height - 1);
            RayTracer::Ray r = _camera.ray(u, v);

            closest = rayToPrimitiveBVH(r, std::weak_ptr<Primitive::IPrimitive>());
            if (!closest) {
                pixel = BLACK;
            } else {
                fst_hitted = closest->hits(r);
                pixel = calculateColor(closest, fst_hitted, r);
            }
            _output[id].push_back(Utils::Writer::writeColor(pixel));
        }
    }
}

void Scene::writeOutput(int sizeY, int sizeX) const {
    for (int y = sizeY; y >= 0; y--) {
        for (int x = 0; x < sizeX; x++) {
            std::cout << _output[y][x] << std::endl;
        }
    }
}

void Scene::moveCamera(Math::Vector3D vector) {
    Math::Vector3D U = _camera.getVectorU();
    Math::Vector3D V = _camera.getVectorV();
    Math::Vector3D W = _camera.getVectorW();
    U = U.normalize();
    V = V.normalize();
    W = W.normalize();
    Math::Vector3D rotatedVector =
        U * vector.getX() +
        V * vector.getY() +
        W * vector.getZ();
    _camera.setOrigin(_camera.getOrigin() + rotatedVector);
    _camera.getScreen().setOrigin(_camera.getScreen().getOrigin() + rotatedVector);
}

void Scene::rotateCamera(Math::Rotation3D rotation) {
    double radX = Math::AMath::degToRad(rotation.getX());
    double radY = Math::AMath::degToRad(rotation.getY());
    double radZ = Math::AMath::degToRad(rotation.getZ());

    Math::Vector3D MRXx(1, 0, 0);
    Math::Vector3D MRXy(0, cos(radX), -sin(radX));
    Math::Vector3D MRXz(0, sin(radX), cos(radX));
    Math::Vector3D MRYx(cos(radY), 0, sin(radY));
    Math::Vector3D MRYy(0, 1, 0);
    Math::Vector3D MRYz(-sin(radY), 0, cos(radY));
    Math::Vector3D MRZx(cos(radZ), -sin(radZ), 0);
    Math::Vector3D MRZy(sin(radZ), cos(radZ), 0);
    Math::Vector3D MRZz(0, 0, 1);
    Math::Matrix MRX(MRXx, MRXy, MRXz);
    Math::Matrix MRY(MRYx, MRYy, MRYz);
    Math::Matrix MRZ(MRZx, MRZy, MRZz);
    Math::Matrix MR = MRZ * MRY * MRX;

    Math::Point3D cameraOrigin = _camera.getOrigin();
    Math::Point3D screenOrigin = _camera.getScreen().getOrigin();
    Math::Vector3D cameraToScreen = screenOrigin - cameraOrigin;
    Math::Vector3D rotatedCameraToScreen = cameraToScreen * MR;
    Math::Point3D newScreenOrigin = cameraOrigin + rotatedCameraToScreen;

    Math::Vector3D newVectorU = _camera.getVectorU() * MR;
    Math::Vector3D newVectorV = _camera.getVectorV() * MR;
    Math::Vector3D newVectorW = _camera.getVectorW() * MR;
    newVectorU = newVectorU.normalize();
    newVectorV = newVectorV.normalize();
    newVectorW = newVectorW.normalize();

    double aspectRatio = static_cast<double>(_camera.getResolution().first) / _camera.getResolution().second;
    double fovRad = (_camera.getFieldOfView() * RAYTRACER_PI) / 180.0;
    double distance = 1.0;
    double halfHeight = tan(fovRad / 2.0) * distance;
    double halfWidth = halfHeight * aspectRatio;

    Math::Vector3D newBottomSide = newVectorU * (2 * halfWidth);
    Math::Vector3D newLeftSide = newVectorW * (2 * halfHeight);
    RayTracer::Camera::Screen newScreen(newScreenOrigin, newBottomSide, newLeftSide);
    RayTracer::Camera newCamera(
        cameraOrigin,
        _camera.getResolution(),
        _camera.getFieldOfView(),
        newVectorU,
        newVectorV,
        newVectorW
    );
    newCamera.setScreen(newScreen);
    _camera = newCamera;
}

void Scene::setThreadsRunning(bool state) {
    _threadsRunning = state;
}

bool Scene::getThreadsRunning() const {
    return _threadsRunning;
}

void Scene::interruptThreads() {
    _threadsRunning = false;

    for (auto& thread : _threads) {
        if (thread.joinable()) {
            thread.join();
        }
    }

    _threads.clear();
}

void Scene::startThreads(int width, int height, Mode mode) {
    interruptThreads();
    _threadsRunning = true;

    if (mode == PPM) {
        for (int i = 0; i < THREAD_NUMBER; i++) {
            _threads.push_back(std::thread(&Scene::calculatePixelPPM, this, width, height, i));
        }
    } else if (mode == SFML) {
        for (int i = 0; i < THREAD_NUMBER; i++) {
            if (_asa == ON)
                _threads.push_back(std::thread(&Scene::calculatePixelGraphicalASA, this, width, height, i));
            else
                _threads.push_back(std::thread(&Scene::calculatePixelGraphical, this, width, height, i));
        }
    }
}

void Scene::run(std::string filename)
{
    _graph.get()->setBVHNode(_primitives);

    int width = _camera.getResolution().first;
    int height = _camera.getResolution().second;

    if (_mode == SFML) {
        _graphic.setup(width, height, *this);
        startThreads(width, height, _mode);
        _graphic.run(filename);
        _graphic.setRunning(false);
        for (int i = 0; i < THREAD_NUMBER; i++) {
            _threads[i].join();
        }
    } else if (_mode == PPM) {
        _output.resize(THREAD_NUMBER);
        Utils::Writer::writePPMHeader(width, height);
        startThreads(width, height, _mode);
        for (int i = 0; i < THREAD_NUMBER; i++) {
            _threads[i].join();
        }
        writeOutput(THREAD_NUMBER - 1, (width * height) / THREAD_NUMBER);
    }
}

extern "C"
{
    RAYTRACER_PLUGIN_EXPORT
    IScene *create_Scene()
    {
        return new Scene();
    }
}
