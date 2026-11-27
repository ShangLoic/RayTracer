# Building the RayTracer on Windows

This document explains how to configure, compile, and run the RayTracer natively on Windows using **CMake, MSVC, and VCPKG**.

## 1. Prerequisites

Make sure the following tools are installed:

- **Visual Studio Build Tools** (MSVC compiler)
- **CMake**
- **VCPKG** for dependency management
- **Git**

The project uses C++17 and relies on external libraries such as SFML and libconfig++.

---

## 2. Open a Terminal

Open a PowerShell terminal and navigate to the project directory:

```powershell
cd C:\Projects\CAU\Image_Processing\RayTracer
```

Make sure your dependencies and environment are properly configured.

---

## 3. Configure the Project

Generate the Windows build files using CMake and the Visual Studio compiler:

```powershell
cmake -B build-windows -S . -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
```

> Replace `C:/vcpkg` with your actual VCPKG installation path if necessary.

This command generates the project configuration inside the `build-windows` directory.

---

## 4. Compile the Project

Compile the project in Release mode:

```powershell
cmake --build build-windows --config Release
```

The executable and plugins are generated inside the build directory.

To compile in Debug mode instead:

```powershell
cmake --build build-windows --config Debug
```

---

## 5. Run the RayTracer

Run the executable with a scene configuration file:

```powershell
.\build-windows\Release\raytracer.exe .\scenes\scene.cfg
```

You can also specify the rendering backend if supported:

```powershell
.\build-windows\Release\raytracer.exe .\scenes\scene.cfg "-SFML"
```

Make sure the plugins and required DLLs are available in the expected directories before launching the program.

---

## 6. Clean and Rebuild

If you encounter configuration or compilation issues, you can clean the build directory and start again:

```powershell
Remove-Item -Recurse -Force .\build-windows
```

Then configure and compile the project again using the previous commands.

---

## Build Summary

| Step | Command | Purpose |
|---|---|---|
| Configure | `cmake -B build-windows -S . ...` | Generate build files |
| Compile | `cmake --build build-windows --config Release` | Compile the project |
| Run | `.\build-windows\Release\raytracer.exe` | Execute the RayTracer |

The project is built natively on Windows using MSVC, without requiring WSL or a Linux environment.
