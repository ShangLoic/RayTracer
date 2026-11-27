/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Camera
*/

#include "Camera.hpp"

namespace {
    constexpr double RAYTRACER_PI = 3.14159265358979323846;
}

RayTracer::Camera::Camera() {
    _origin = DEFAULT_CAMERA_ORIGIN;
    _resolution = DEFAULT_CAMERA_RESOLUTION;
    _fieldOfView = DEFAULT_CAMERA_FOV;

    _vectorU = DEFAULT_CAMERA_VECTOR_U;
    _vectorV = DEFAULT_CAMERA_VECTOR_V;
    _vectorW = DEFAULT_CAMERA_VECTOR_W;

    double d = 1.0;
    double aspectRatio = _resolution.first / _resolution.second;
    double fovRad = (_fieldOfView * RAYTRACER_PI) / 180.0;
    double halfHeight = tan(fovRad / 2.0) * d;
    double halfWidth = halfHeight * aspectRatio;

    Math::Point3D screenCenter = _origin + (_vectorV * d);
    Math::Vector3D bottomSide = _vectorU * (2 * halfWidth);
    Math::Vector3D leftSide = _vectorW * (2 * halfHeight);
    Math::Point3D screenOrigin = screenCenter - (_vectorU * halfWidth) - (_vectorW * halfHeight);

    _screen = Screen(screenOrigin, bottomSide, leftSide);
}

RayTracer::Camera::Camera(Math::Point3D origin, std::pair<double, double> resolution, int fieldOfView,
            Math::Vector3D vectorU, Math::Vector3D vectorV, Math::Vector3D vectorW) {
    _origin = origin;
    _resolution = resolution;
    _fieldOfView = fieldOfView;
    _vectorU = vectorU;
    _vectorV = vectorV;
    _vectorW = vectorW;

    double distanceToScreen = 1.0;
    double fieldOfViewRadians = _fieldOfView * RAYTRACER_PI / 180.0;
    double screenHeight = 2.0 * distanceToScreen * tan(fieldOfViewRadians / 2.0);
    double screenWidth = screenHeight * (_resolution.first / _resolution.second);

    Math::Point3D screenOrigin = _origin + (_vectorV * distanceToScreen) -
                                (_vectorU * (screenWidth / 2.0)) -
                                (_vectorW * (screenHeight / 2.0));

    Math::Vector3D horizontalVector = _vectorU * screenWidth;  // Vecteur horizontal (largeur totale)
    Math::Vector3D verticalVector = _vectorW * screenHeight;   // Vecteur vertical (hauteur totale)
    _screen = Screen(screenOrigin, horizontalVector, verticalVector);
}

RayTracer::Camera::~Camera() {}

RayTracer::Ray RayTracer::Camera::ray(double u, double v) {
    Math::Point3D point = _screen.pointAt(u, v);
    Math::Vector3D vector = point - _origin;

    return Ray(_origin, vector.normalize());
}

void RayTracer::Camera::setOrigin(Math::Point3D origin) {
    _origin = origin;
}

Math::Point3D RayTracer::Camera::getOrigin() const {
    return _origin;
}

void RayTracer::Camera::setScreen(Screen screen) {
    _screen = screen;
}

RayTracer::Camera::Screen RayTracer::Camera::getScreen() const {
    return _screen;
}

Math::Vector3D RayTracer::Camera::getVectorU() const
{
    return _vectorU;
}

void RayTracer::Camera::setVectorU(Math::Vector3D _vectorU)
{
    _vectorU = _vectorU;
}

Math::Vector3D RayTracer::Camera::getVectorV() const
{
    return _vectorV;
}

void RayTracer::Camera::setVectorV(Math::Vector3D _vectorV)
{
    _vectorV = _vectorV;
}

Math::Vector3D RayTracer::Camera::getVectorW() const
{
    return _vectorW;
}

void RayTracer::Camera::setVectorW(Math::Vector3D _vectorW)
{
    _vectorW = _vectorW;
}

void RayTracer::Camera::setResolution(std::pair<double, double> resolution) {
    _resolution = resolution;
}

std::pair<double, double> RayTracer::Camera::getResolution() const {
    return _resolution;
}

void RayTracer::Camera::setFieldOfView(int fieldOfView) {
    _fieldOfView = fieldOfView;
}

int RayTracer::Camera::getFieldOfView() const {
    return _fieldOfView;
}

RayTracer::Camera::Screen::Screen(Math::Point3D origin, Math::Vector3D vectorU, Math::Vector3D vectorV) {
    setOrigin(origin);
    setVectorU(vectorU);
    setVectorV(vectorV);
    setVectorW(Math::Vector3D(0, 0, 0));
}

RayTracer::Camera::Screen::~Screen() {}

Math::Vector3D RayTracer::Camera::Screen::getVectorU() const
{
    return _vectorU;
}

void RayTracer::Camera::Screen::setVectorU(Math::Vector3D vectorU)
{
    _vectorU = vectorU;
}

Math::Vector3D RayTracer::Camera::Screen::getVectorV() const
{
    return _vectorV;
}

void RayTracer::Camera::Screen::setVectorV(Math::Vector3D vectorV)
{
    _vectorV = vectorV;
}

Math::Vector3D RayTracer::Camera::Screen::getVectorW() const
{
    return _vectorW;
}

void RayTracer::Camera::Screen::setVectorW(Math::Vector3D vectorW)
{
    _vectorW = vectorW;
}

void RayTracer::Camera::Screen::setOrigin(Math::Point3D origin) {
    _origin = origin;
}

Math::Point3D RayTracer::Camera::Screen::getOrigin() const {
    return _origin;
}

Math::Point3D RayTracer::Camera::Screen::pointAt(double u, double v) {
    Math::Vector3D vectorX = getVectorU() * u;
    Math::Vector3D vectorY = getVectorV() * v;

    return getOrigin() + vectorX + vectorY;
}
