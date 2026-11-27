/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Graphic
*/

#ifndef GRAPHIC_HPP_
#define GRAPHIC_HPP_

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <atomic>
#include <random>
#include <memory>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include "../../Utils/StandardValue.hpp"
#include "../../Utils/Enums.hpp"
#include "../../Primitives/IPrimitive.hpp"
#include "../../Utils/Parser/Parser.hpp"

class Scene;

class Graphic {
    public:
        Graphic() {};
        ~Graphic() {};

        void setup(int width, int height, Scene &scene);
        std::vector<std::pair<int, int>> getGrid() const;
        bool isRunning() const;
        void setRunning(bool state);
        void fillGrid();

        void setPixelToImage(std::pair<int, int> position, Color color);
        void run(std::string filename);

        void convertInputs(sf::Keyboard::Key key);
        void rotationIntraction(sf::CircleShape &departureCircle, sf::CircleShape &arrivalCircles, int &i, bool &fadeAway, sf::Vertex line[]);
        void move(Math::Vector3D vector);
        void rotate(Math::Rotation3D rotation);
        void hotReload(std::string filename);
    protected:
    private:
        void setResolution(int width, int height);
        void startGraphical();

        Scene *_scene;

        sf::RenderWindow _window;
        sf::Event _event;
        sf::VideoMode _mode;
        sf::Image _icon;

        sf::Image _image;
        sf::Texture _texture;
        sf::Sprite _sprite;

        sf::Clock clock;
        sf::Time elapsed;

        int _width;
        int _height;
        std::atomic<bool> _running;

        std::vector<std::pair<int, int>> _grid;

        sf::Vector2i _mousePos;
        sf::Vector2f _initialPosition;
        sf::Vector2f _finalPosition;
        sf::Vector2f _delta;
};

#endif /* !GRAPHIC_HPP_ */
