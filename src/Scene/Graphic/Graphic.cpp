/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Graphic
*/

#include "../Scene.hpp"

void Graphic::setup(int width, int height, Scene &scene) {
    _running = true;
    _scene = &scene;

    setResolution(width, height);
    fillGrid();
    startGraphical();
}

void Graphic::fillGrid() {
    std::vector<std::pair<int, int>> grid;

    _grid.clear();
    for (int y = 0; y < _height; y++) {
        for (int x = 0; x < _width; x++) {
            _grid.emplace_back(y, x);
        }
    }

    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(_grid.begin(), _grid.end(), g);
}

void Graphic::setResolution(int width, int height) {
    _width = width;
    _height = height;
}

void Graphic::startGraphical() {
    _mode.bitsPerPixel = BITS_PER_PIX;
    _mode.height = _height;
    _mode.width = _width;
    _window.create(_mode, "RayTracer");
    // _icon.loadFromFile(ICON_PATH);
    // _window.setIcon(ICON_WIDTH, ICON_HEIGHT, _icon.getPixelsPtr());

    _image.create(_width, _height, sf::Color::Black);
    _texture.create(_width, _height);
    _sprite.setTexture(_texture);
}

std::vector<std::pair<int, int>> Graphic::getGrid() const{
    return _grid;
}

bool Graphic::isRunning() const {
    return _running;
}

void Graphic::setRunning(bool state) {
    _running = state;
}

void Graphic::setPixelToImage(std::pair<int, int> position, Color color) {
    sf::Color pixel(color.getRed(), color.getGreen(), color.getBlue());

    _image.setPixel(position.second, position.first, pixel);
}


void Graphic::convertInputs(sf::Keyboard::Key key) {
    Math::Vector3D vector;

    switch (key) {
        case sf::Keyboard::Z:
            vector = Math::Vector3D(0, -DEFAULT_MOVEMENT_VALUE, 0);
            break;
        case sf::Keyboard::S:
            vector = Math::Vector3D(0, DEFAULT_MOVEMENT_VALUE, 0);
            break;
        case sf::Keyboard::Q:
            vector = Math::Vector3D(DEFAULT_MOVEMENT_VALUE, 0, 0);
            break;
        case sf::Keyboard::D:
            vector = Math::Vector3D(-DEFAULT_MOVEMENT_VALUE, 0, 0);
            break;
        case sf::Keyboard::A:
            vector = Math::Vector3D(0, 0, DEFAULT_MOVEMENT_VALUE);
            break;
        case sf::Keyboard::E:
            vector = Math::Vector3D(0, 0, -DEFAULT_MOVEMENT_VALUE);
            break;
        default:
            return;
    }
    move(vector);
}

void Graphic::move(Math::Vector3D vector) {
    _scene->interruptThreads();
    _scene->moveCamera(vector);
    fillGrid();
    _scene->startThreads(_width, _height, SFML);
}

void Graphic::rotate(Math::Rotation3D rotation) {
    _scene->interruptThreads();
    _scene->rotateCamera(rotation);
    fillGrid();
    _scene->startThreads(_width, _height, SFML);
}

void Graphic::rotationIntraction(sf::CircleShape &departureCircle, sf::CircleShape &arrivalCircle, int &i, bool& fadeAway, sf::Vertex line[]) {
    float rotationX = 0.f;
    float rotationY = 0.f;
    float rotationZ = 0.f;
    sf::Clock clock;

    if (_event.mouseButton.button == sf::Mouse::Right) {
        if (_event.type == sf::Event::MouseButtonPressed) {
            clock.restart();
            fadeAway = false;
            i = 128;
            departureCircle.setPosition(static_cast<float>(_mousePos.x), static_cast<float>(_mousePos.y));
            _initialPosition = sf::Vector2f(static_cast<float>(_mousePos.x), static_cast<float>(_mousePos.y));
            arrivalCircle.setFillColor(sf::Color(0, 200, 0, 128));
            arrivalCircle.setOutlineColor(sf::Color(0, 255, 0));
            departureCircle.setFillColor(sf::Color(0, 0, 200, 128));
            departureCircle.setOutlineColor(sf::Color(0, 0, 255));
            line[0].color.a = i + 127;
        }
        if (_event.type == sf::Event::MouseButtonReleased) {
            fadeAway = true;
            clock.restart();
            _finalPosition = sf::Vector2f(static_cast<float>(_mousePos.x), static_cast<float>(_mousePos.y));
            _delta = _finalPosition - _initialPosition;
            rotationX = static_cast<float>(_delta.y) * 0.1f;
            rotationZ = static_cast<float>(_delta.x) * 0.1f;
            rotate(Math::Rotation3D(rotationX, 0, rotationZ));
        }
    }
    if (sf::Mouse::isButtonPressed(sf::Mouse::Right)) {
        arrivalCircle.setPosition(static_cast<float>(_mousePos.x), static_cast<float>(_mousePos.y));
    }
    if (fadeAway) {
        if (clock.getElapsedTime().asMilliseconds() % 4 == 0) {
            if (i > -128) {
                i--;
                if (i > 0) {
                    departureCircle.setFillColor(sf::Color(0, 0, 200, i));
                    arrivalCircle.setFillColor(sf::Color(0, 200, 0, i));
                }
                if (i > -128) {
                    departureCircle.setOutlineColor(sf::Color(0, 0, 255, std::max(0, 127 + i)));
                    arrivalCircle.setOutlineColor(sf::Color(0, 255, 0, std::max(0, 127 + i)));
                    line[0].color.a = i + 127;
                }
            }
            if (i <= -255) {
                fadeAway = false;
            }
        }
    }
}



void Graphic::hotReload(std::string filename)
{
    static sf::Clock clock;
    static std::filesystem::file_time_type lastModified = std::filesystem::last_write_time(filename);  // ou membre de classe

    if (clock.getElapsedTime().asSeconds() >= 2.0f) {
        clock.restart();

        if (!std::filesystem::exists(filename)) {
            std::cout << "Le fichier a été supprimé." << std::endl;
            return;
        }

        auto currentModified = std::filesystem::last_write_time(filename);
        if (currentModified != lastModified) {
            lastModified = currentModified;
            Utils::Parser _parser;
            _parser.openfile(filename);
            _scene->setPrimitives(_parser.getPrimitives());
            _scene->setLights(_parser.getLights());
            _scene->setCamera(_parser.getCamera());
            _scene->run(filename);
        }
    }
    sf::sleep(sf::milliseconds(100));
}

void Graphic::run(std::string filename)
{
    sf::CircleShape arrivalCircle;
    sf::CircleShape departureCircle;
    sf::Vertex line[2];
    bool fadeAway = false;

    departureCircle.setFillColor(sf::Color(0, 0, 200, 0));
    departureCircle.setOutlineColor(sf::Color(0, 0, 255, 0));
    departureCircle.setOutlineThickness(1);
    departureCircle.setRadius(10);
    departureCircle.setPosition(0, 0);
    departureCircle.setOrigin(departureCircle.getRadius(), departureCircle.getRadius());

    arrivalCircle.setFillColor(sf::Color(0, 200, 0, 0));
    arrivalCircle.setOutlineColor(sf::Color(0, 255, 0, 0));
    arrivalCircle.setOutlineThickness(1);
    arrivalCircle.setRadius(10);
    arrivalCircle.setPosition(1000, 500);
    arrivalCircle.setOrigin(arrivalCircle.getRadius(), arrivalCircle.getRadius());
    line[0] = sf::Vertex(sf::Vector2f(1, 1));
    line[0].color = sf::Color(255, 255, 255, 0);
    line[1] = sf::Vertex(sf::Vector2f(1000, 500));
    line[1].color = sf::Color(255, 255, 255, 10);

    int i = 128;

    while (_window.isOpen()) {
        _mousePos = sf::Mouse::getPosition(_window);
        while (_window.pollEvent(_event)) {
            if (_event.type == sf::Event::Closed ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape)) {
                _window.close();
                _running = false;
            }
            if (_event.type == sf::Event::KeyPressed) {
                convertInputs(_event.key.code);
            }
        }
        rotationIntraction(departureCircle, arrivalCircle, i, fadeAway, line);
        hotReload(filename);
        _texture.update(_image);
        _window.clear();
        _window.draw(_sprite);


        line[0].position = sf::Vector2f(departureCircle.getPosition().x, departureCircle.getPosition().y);
        line[1].position = sf::Vector2f(arrivalCircle.getPosition().x, arrivalCircle.getPosition().y);
        _window.draw(departureCircle);
        _window.draw(arrivalCircle);
        _window.draw(line, 2, sf::Lines);

        _window.display();
    }
    return;
}
