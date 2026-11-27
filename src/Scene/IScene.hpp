/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** IScene
*/

#ifndef ISCENE_HPP_
#define ISCENE_HPP_
#include "../RayTracer/Camera.hpp"
#include "../Primitives/IPrimitive.hpp"
#include "../Light/ILight.hpp"
#include "../Utils/Enums.hpp"
#include "../BVH/BVHNode/BVHNode.hpp"
#include <vector>
#include <memory>

class IScene {
    public:
        virtual ~IScene() = default;

        virtual void setLights(std::vector<std::shared_ptr<Light::ILight>> lights) = 0;
        virtual std::vector<std::shared_ptr<Light::ILight>> getLights() const = 0;
        virtual void setPrimitives(std::vector<std::shared_ptr<Primitive::IPrimitive>> primitives) = 0;
        virtual std::vector<std::shared_ptr<Primitive::IPrimitive>> getPrimitives() const = 0;
        virtual void setCamera(RayTracer::Camera camera) = 0;
        virtual RayTracer::Camera getCamera() const = 0;
        virtual void setMode(Mode mode) = 0;
        virtual void setASA(ASA asa) = 0;


        virtual void addLights(std::shared_ptr<Light::ILight> light) = 0;
        virtual void addPrimitives(std::shared_ptr<Primitive::IPrimitive> primitive) = 0;
        virtual void run(std::string filename) = 0;

        virtual std::shared_ptr<Primitive::IPrimitive> rayToPrimitiveBVH(RayTracer::Ray ray, std::weak_ptr<Primitive::IPrimitive> prim) = 0;
        virtual Color calculateColor(std::weak_ptr<Primitive::IPrimitive> prim, DataHits dataHit, RayTracer::Ray ray) = 0;

        virtual void calculatePixelGraphical(int width, int height, int start) = 0;
        virtual void calculatePixelGraphicalASA(int width, int height, int start) = 0;

        virtual void calculatePixelPPM(int width, int height, int id) = 0;
        virtual void writeOutput(int sizeY, int sizeX) const = 0;

        virtual void interruptThreads() = 0;
        virtual void startThreads(int width, int height, Mode mode) = 0;
    protected:
    private:
};

#endif /* !ISCENE_HPP_ */
