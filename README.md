# RAYTRACER

## YOUR CPU GOES BRRRRR!

A modular and extensible raytracer written in C++ that renders realistic 3D scenes described via configuration files. Supports multiple primitives, transformations, and lighting types, with output rendered to a PPM image.

---

## 🛠️ Build & Compilation

### 🔧 Requirements

* C++ compiler (C++17 or higher recommended)
* Make or CMake
* `libconfig++`
* Optional: `SFML` (for bonus display features)

### 🧱 Using Makefile

```sh
make        # Builds the project
make clean  # Removes object files
make fclean # Cleans all build and binary files
make re     # Rebuilds the project from scratch
```

### ⚙️ Using CMake

```sh
mkdir build && cd build
cmake .. -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build .
cd ..
```

The binary will be created as:

```
./raytracer
./plugins/
```

---

## 🚀 Usage

```sh
./raytracer <SCENE_FILE>
```

### 🔍 Help

```sh
./raytracer --help
```

---

## ✅ Mandatory Features

* **Primitives**: Sphere, Plane
* **Transformations**: Translation
* **Lighting**: Ambient, Directional
* **Materials**: Flat Color
* **Scene Parsing**: Load via external file (libconfig++ recommended)
* **Interface**: Output image in PPM format
* **Error Handling**: stderr output and exit with code `84` on error

---

## 💡 Bonus Features

### Should (Recommended)

* Primitives: Cylinder, Cone
* Transformations: Rotation
* Lighting: Drop shadows

### Could (Advanced)

* Complex primitives: Torus, Möbius strip, Fractals, OBJ import
* Textures: Procedural (Perlin, Chessboard), Image file, Normal mapping
* Lighting: Phong model, Multiple lights, Colored light
* Effects: Reflection, Refraction, Transparency
* Optimizations: Multithreading, Space partitioning, Clustering
* Interface: Live display, Preview mode, Scene reload

---

## 🧩 Architecture

### Interfaces

* Primitives and lights implemented using interfaces to allow for extensibility.

### Plugins

* Optional plugin support using `.so` files placed in `./plugins/`
* Plugin system can handle:

  * Primitives
  * Lights
  * Scene loaders
  * Renderers

### Design Patterns Used

* **Factory**: For object creation (e.g., primitives, lights)
* **Builder**: For assembling complex scenes from config

---

## 🖼️ Scene File Example (libconfig++)

```cfg
camera:
{
    resolution = { width = 1920; height = 1080; };
    position = { x = 0; y = -100; z = 20; };
    rotation = { x = 0; y = 0; z = 0; };
    fieldOfView = 72.0;
};

objects : {
    obj = (
        {
            path = "objects/Shrek.obj";
        },
        {
            path = "objects/teapot.obj";
        }
    );
};

scenes : {
    scene = (
        {
            path = "otherscene.cfg";
        },
        {
            path = "scene2.cfg";
        }
    );
};

primitives:
{
    spheres = (
        { x = 60; y = 5; z = 40; r = 25; color = { r = 255; g = 64; b = 64; }; },
        { x = -40; y = 20; z = -10; r = 35; color = { r = 64; g = 255; b = 64; }; }
    );
    planes = (
        { axis = "Z"; position = -20; color = { r = 64; g = 64; b = 255; }; }
    );
};

lights:
{
    ambient = 0.4;
    diffuse = 0.6;
    point = (
        { x = 400; y = 100; z = 500; }
    );
    directional = ();
};
```

---

## 📁 Repository Structure

```
.
├── raytracer         # Main binary after build
├── plugins/          # Optional plugin .so files
├── scenes/           # Example scene files (.cfg)
├── screenshots/      # Output renders (.ppm)
├── src/              # C++ source code
├── include/          # Headers
├── bonus/            # All bonus code and optional Makefile
├── Makefile          # Build instructions
└── README.md         # You're reading it!
```

---

## 🧪 Defense Preparation

Prepare and showcase:

* Scene files demonstrating each feature
* Screenshots (.ppm) of rendered scenes
* Explanation of architecture & design patterns
* If available: live display or preview features

---

## 📜 License

EPITECH.

---

