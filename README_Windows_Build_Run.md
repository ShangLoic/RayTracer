# RayTracer — Build & Run on Windows (Visual Studio)

This document explains how to configure, build, and run the RayTracer natively on Windows using Visual Studio and CMake.

## 1. Requirements

Install the following tools:

- **Visual Studio 2022** with the *Desktop development with C++* workload.
  - MSVC C++ compiler and Windows SDK
  - CMake support for Visual Studio
- **CMake**
- **vcpkg**, with the dependencies required by this project installed.
- Git (if cloning the repository).

> The project is built with the Visual Studio 2022 generator (`Visual Studio 17 2022`) and the vcpkg toolchain. The example commands below assume vcpkg is installed at `C:\dev\vcpkg`. If it is installed elsewhere, update the toolchain path.

## 2. Open the project

Clone or extract the repository, then open a terminal (PowerShell) in the project root — the folder containing `CMakeLists.txt`.

You can also open this folder in Visual Studio using **File → Open → Folder**. Visual Studio will detect the CMake project.

## 3. Configure the CMake build

Run this command from the project root:

```powershell
cmake -S . -B build-vs `
    -G "Visual Studio 17 2022" `
    -DCMAKE_TOOLCHAIN_FILE="C:/dev/vcpkg/scripts/buildsystems/vcpkg.cmake"
```

This creates the `build-vs` directory and generates a Visual Studio build for the project.

If configuration fails, check that Visual Studio's C++ workload, CMake, vcpkg, and the project's dependencies are installed.

## 4. Build

### Debug

```powershell
cmake --build build-vs --config Debug --parallel
```

The Debug executable is expected at:

```text
build-vs\Debug\raytracer.exe
```

### Release

```powershell
cmake --build build-vs --config Release --parallel
```

The Release executable is expected at:

```text
build-vs\Release\raytracer.exe
```

CMake builds the executable and the project's plugin DLLs. The configuration (`Debug` or `Release`) determines which output directory and dependency variants are used.

## 5. Run the RayTracer

Run the executable from the repository root so relative paths in scene configuration files can resolve as expected.

### PPM output

```powershell
.\build-vs\Release\raytracer.exe .\scenes\02_test_sphere.cfg
```

### SFML display mode

```powershell
.\build-vs\Release\raytracer.exe .\scenes\02_test_sphere.cfg "-SFML"
```

### Debug build

Replace `Release` with `Debug` in the executable path when running a Debug build.

> Use a `.cfg` file located in the `scenes` directory, or replace the example filename with another scene configuration.

## 6. DLL search path on Windows

The plugin DLLs and their runtime dependencies are placed in the build output's plugin directories. Windows must be able to locate these DLLs when the executable dynamically loads plugins.

For a PowerShell session, add the scene-plugin directory and the Debug runtime directory to `PATH` before launching the Debug build:

```powershell
$pluginDir = (Resolve-Path ".\build-vs\Debug\plugins\scenes").Path
$debugCrt = "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Redist\MSVC\14.51.36231\debug_nonredist\x64\Microsoft.VC145.DebugCRT"
$env:PATH = "$pluginDir;$debugCrt;$env:PATH"
```

Then run:

```powershell
.\build-vs\Debug\raytracer.exe .\scenes\02_test_sphere.cfg "-SFML"
```

The `PATH` modification applies only to the current PowerShell session. Close the terminal to discard it.

For **Release**, add the plugin dependency folder to `PATH` before launching. For example:

```powershell
$pluginDir = (Resolve-Path ".\build-vs\Release\plugins\scenes").Path
$env:PATH = "$pluginDir;$env:PATH"
```

Then run the Release executable:

```powershell
.\build-vs\Release\raytracer.exe .\scenes\02_test_sphere.cfg "-SFML"
```

If the Debug CRT directory differs on another machine or Visual Studio installation, update `$debugCrt` to the installed Visual Studio Debug CRT directory. Debug runtime DLLs are development components and should not be redistributed as application dependencies.

## 7. Scene files and assets

Scene configurations are stored in `scenes`. Keep any referenced assets (for example, OBJ models and their material/texture files, if used) in the expected project directories and preserve relative paths when packaging the project.

To run another scene, change the `.cfg` argument in the command:

```powershell
.\build-vs\Release\raytracer.exe .\scenes\<scene-name>.cfg "-SFML"
```

## 8. Source submission package

Before creating the source submission archive:

1. Confirm the project builds from a clean configuration.
2. Include the source code, `CMakeLists.txt`, required CMake files, scene configurations, assets, and any project documentation.
3. Include the runtime files required to execute the submitted build (executable, plugin DLLs, and non-system dependency DLLs), as required by the assignment.
4. Do not include temporary debug logs, unrelated files, or unnecessary intermediate build products.
5. Verify that the archive contains the complete project and that its contents can be extracted.

The assignment's source archive naming convention is:

```text
Team0_teamname_Src.zip
```

Replace `Team0_teamname` with the team's actual identifier and name. Check the assignment submission instructions for the final upload location and deadline.

## 9. Quick reference

| Action | Command |
|---|---|
| Configure Visual Studio 2022 build | `cmake -S . -B build-vs -G "Visual Studio 17 2022" -DCMAKE_TOOLCHAIN_FILE="C:/dev/vcpkg/scripts/buildsystems/vcpkg.cmake"` |
| Build Debug | `cmake --build build-vs --config Debug --parallel` |
| Build Release | `cmake --build build-vs --config Release --parallel` |
| Run PPM (Release) | `.\build-vs\Release\raytracer.exe .\scenes\02_test_sphere.cfg` |
| Run SFML (Release) | `.\build-vs\Release\raytracer.exe .\scenes\02_test_sphere.cfg "-SFML"` |
