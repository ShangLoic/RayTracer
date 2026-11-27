/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Scene
*/

#pragma once
#include "IScene.hpp"
#include "../Utils/Writer/Writer.hpp"
#include <thread>
#include <memory>
#include "../Light/ILight.hpp"
#include "Graphic/Graphic.hpp"
#include "../Utils/Enums.hpp"
#include "../Math/Matrix/Matrix.hpp"
#include <stack>

class Scene : public IScene {
    public:
        Scene();
        ~Scene();

        void setLights(std::vector<std::shared_ptr<Light::ILight>> lights) override;
        std::vector<std::shared_ptr<Light::ILight>> getLights() const override;
        void setPrimitives(std::vector<std::shared_ptr<Primitive::IPrimitive>> primitives) override;
        std::vector<std::shared_ptr<Primitive::IPrimitive>> getPrimitives() const override;
        void setCamera(RayTracer::Camera camera) override;
        RayTracer::Camera getCamera() const override;
        void moveCamera(Math::Vector3D vector);
        void rotateCamera(Math::Rotation3D rotation);
        void setMode(Mode mode) override;
        void setASA(ASA asa) override;

        void addLights(std::shared_ptr<Light::ILight> light) override;
        void addPrimitives(std::shared_ptr<Primitive::IPrimitive> primitive) override;

        void run(std::string filename) override;
        int rayToPrimitiveBehind(RayTracer::Ray ray, int primitive);
        Color handleTransparency(std::weak_ptr<Primitive::IPrimitive> prim, DataHits dataHit, RayTracer::Ray ray);

        Color calculateColor(std::weak_ptr<Primitive::IPrimitive> prim, DataHits dataHit, RayTracer::Ray ray);

        void calculatePixelGraphical(int width, int height, int start) override;
        void calculatePixelGraphicalASA(int width, int height, int start) override;

        void calculatePixelPPM(int width, int height, int id) override;
        void writeOutput(int sizeY, int sizeX) const override;

        void setThreadsRunning(bool state);
        bool getThreadsRunning() const;

        void interruptThreads();
        void startThreads(int width, int height, Mode mode);
        double computeColorVariance(const std::vector<Color>& samples);

        std::shared_ptr<Primitive::IPrimitive> rayToPrimitiveBVH(RayTracer::Ray ray, std::weak_ptr<Primitive::IPrimitive> prim) override;
    protected:
    private:
        std::vector<std::shared_ptr<Light::ILight>> _lights;
        std::vector<std::shared_ptr<Primitive::IPrimitive>> _primitives;
        RayTracer::Camera _camera;

        Graphic _graphic;

        std::vector<std::vector<std::string>> _output;
        std::vector<std::thread> _threads;
        std::atomic<bool> _threadsRunning;
        Mode _mode;
        ASA _asa;
        std::unique_ptr<BVHNode> _graph;
};
