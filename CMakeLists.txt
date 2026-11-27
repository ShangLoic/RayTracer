
cmake_minimum_required(VERSION 3.20)

project(RayTracer
    VERSION 1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)


# =========================
# Dependencies
# =========================

if(WIN32)

    find_package(SFML 2.6 COMPONENTS graphics window system audio REQUIRED)
    find_package(libconfig CONFIG REQUIRED)

    add_library(raytracer_sfml INTERFACE)
    target_link_libraries(raytracer_sfml INTERFACE
        sfml-graphics
        sfml-window
        sfml-system
        sfml-audio
    )

    add_library(raytracer_libconfig INTERFACE)
    target_link_libraries(raytracer_libconfig INTERFACE
        libconfig::libconfig++
    )

else()

    find_package(PkgConfig REQUIRED)

    pkg_check_modules(LIBCONFIG REQUIRED IMPORTED_TARGET libconfig++)

    pkg_check_modules(SFML REQUIRED IMPORTED_TARGET
        sfml-graphics
        sfml-window
        sfml-system
        sfml-audio
    )

    add_library(raytracer_sfml INTERFACE)
    target_link_libraries(raytracer_sfml INTERFACE
        PkgConfig::SFML
    )

    add_library(raytracer_libconfig INTERFACE)
    target_link_libraries(raytracer_libconfig INTERFACE
        PkgConfig::LIBCONFIG
    )

endif()

# =========================
# Math library
# =========================

add_library(raytracer_math STATIC
    src/Math/AMath.cpp
    src/Math/Color/Color.cpp
    src/Math/Matrix/Matrix.cpp
    src/Math/Point3D/Point3D.cpp
    src/Math/Rotation3D/Rotation3D.cpp
    src/Math/Vector3D/Vector3D.cpp
)

target_include_directories(raytracer_math PUBLIC
    ${PROJECT_SOURCE_DIR}/src
)

# =========================
# RayTracer Core library
# =========================

add_library(raytracer_core STATIC
    src/RayTracer/Camera.cpp
    src/RayTracer/Ray.cpp
)

target_include_directories(raytracer_core PUBLIC
    ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(raytracer_core PUBLIC
    raytracer_math
)

# =========================
# Primitives Core library
# =========================

add_library(raytracer_primitives STATIC
    src/Primitives/APrimitive.cpp
    src/Primitives/PrimitiveBuilder/PrimitiveBuilder.cpp
)

target_include_directories(raytracer_primitives PUBLIC
    ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(raytracer_primitives PUBLIC
    raytracer_core
)

# =========================
# Lights Core library
# =========================

add_library(raytracer_lights STATIC
    src/Light/ALight.cpp
    src/Light/LightBuilder/LightBuilder.cpp
)

target_include_directories(raytracer_lights PUBLIC
    ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(raytracer_lights PUBLIC
    raytracer_core
)

# =========================
# Scene Core library
# =========================

add_library(raytracer_scene STATIC
    src/Scene/Scene.cpp
)

target_include_directories(raytracer_scene PUBLIC
    ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(raytracer_scene PUBLIC
    raytracer_primitives
    raytracer_lights
    raytracer_sfml
)

# =========================
# BVH library
# =========================

add_library(raytracer_bvh STATIC
    src/BVH/BoundingBox/BoundingBox.cpp
    src/BVH/BVHNode/BVHNode.cpp
)

target_include_directories(raytracer_bvh PUBLIC
    ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(raytracer_bvh PUBLIC
    raytracer_primitives
)

# =========================
# Error library
# =========================

add_library(raytracer_error STATIC
    src/Utils/Error/Error.cpp
)

target_include_directories(raytracer_error PUBLIC
    ${PROJECT_SOURCE_DIR}/src
)

# =========================
# Factory library
# =========================

add_library(raytracer_factory STATIC
    src/Utils/Factory/Factory.cpp
)

target_include_directories(raytracer_factory PUBLIC
    ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(raytracer_factory PUBLIC
    raytracer_error
    raytracer_primitives
    raytracer_lights
)

# =========================
# Dynamic loading library
# =========================

add_library(raytracer_dynamic STATIC
    src/Utils/Libso/Libso.cpp
)

target_include_directories(raytracer_dynamic PUBLIC
    ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(raytracer_dynamic PUBLIC
    ${CMAKE_DL_LIBS}
)

# =========================
# OBJ Loader library
# =========================

add_library(raytracer_objloader STATIC
    src/Utils/ObjLoader/ObjLoader.cpp
)

target_include_directories(raytracer_objloader PUBLIC
    ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(raytracer_objloader PUBLIC
    raytracer_primitives
    raytracer_libconfig
)

# =========================
# Parser library
# =========================

add_library(raytracer_parser STATIC
    src/Utils/Parser/Parser.cpp
)

target_include_directories(raytracer_parser PUBLIC
    ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(raytracer_parser PUBLIC
    raytracer_libconfig
    raytracer_factory
    raytracer_objloader
    raytracer_scene
    raytracer_error
    raytracer_dynamic
)

# =========================
# Writer library
# =========================

add_library(raytracer_writer STATIC
    src/Utils/Writer/Writer.cpp
)

target_include_directories(raytracer_writer PUBLIC
    ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(raytracer_writer PUBLIC
    raytracer_error
)

# =========================
# Plugin system
# =========================

function(add_raytracer_plugin plugin_name plugin_category plugin_output_name plugin_source)

    add_library(${plugin_name} MODULE
        ${plugin_source}
    )

    target_include_directories(${plugin_name} PRIVATE
        ${PROJECT_SOURCE_DIR}/src
    )

    target_link_libraries(${plugin_name} PRIVATE
        raytracer_primitives
        raytracer_core
        raytracer_math
        raytracer_bvh
    )

    if(plugin_category STREQUAL "lights")
        target_link_libraries(${plugin_name} PRIVATE
            raytracer_lights
        )
    endif()

    set_target_properties(${plugin_name} PROPERTIES
        PREFIX ""
        OUTPUT_NAME "${plugin_output_name}"

        LIBRARY_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/$<CONFIG>/plugins/${plugin_category}"
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/$<CONFIG>/plugins/${plugin_category}"
    )

endfunction()

# =========================
# Primitive Plugins
# =========================

add_raytracer_plugin(plugin_sphere primitives Sphere
    src/Primitives/Plugins/Sphere/Sphere.cpp
)

add_raytracer_plugin(plugin_plane primitives Plane
    src/Primitives/Plugins/Plane/Plane.cpp
)

add_raytracer_plugin(plugin_cylinder primitives Cylinder
    src/Primitives/Plugins/Cylinder/Cylinder.cpp
)

add_raytracer_plugin(plugin_cone primitives Cone
    src/Primitives/Plugins/Cone/Cone.cpp
)

add_raytracer_plugin(plugin_disk primitives Disk
    src/Primitives/Plugins/Disk/Disk.cpp
)

add_raytracer_plugin(plugin_triangle primitives Triangle
    src/Primitives/Plugins/Triangle/Triangle.cpp
)

add_raytracer_plugin(plugin_double_cone primitives DoubleCone
    src/Primitives/Plugins/DoubleCone/DoubleCone.cpp
)

add_raytracer_plugin(plugin_infinite_cone primitives InfiniteCone
    src/Primitives/Plugins/InfiniteCone/InfiniteCone.cpp
)

add_raytracer_plugin(plugin_infinite_cylinder primitives InfiniteCylinder
    src/Primitives/Plugins/InfiniteCylinder/InfiniteCylinder.cpp
)

add_raytracer_plugin(plugin_infinite_double_cone primitives InfiniteDoubleCone
    src/Primitives/Plugins/InfiniteDoubleCone/InfiniteDoubleCone.cpp
)

# =========================
# Light Plugins
# =========================

add_raytracer_plugin(plugin_ambient_light lights AmbientLight
    src/Light/Plugins/AmbientLight/AmbientLight.cpp
)

add_raytracer_plugin(plugin_directional_light lights DirectionalLight
    src/Light/Plugins/DirectionalLight/DirectionalLight.cpp
)

add_raytracer_plugin(plugin_point_light lights PointLight
    src/Light/Plugins/PointLight/PointLight.cpp
)

# =========================
# Scene Plugin
# =========================

add_library(plugin_scene MODULE
    src/Scene/Scene.cpp

    src/Math/AMath.cpp
    src/Math/Color/Color.cpp
    src/Math/Matrix/Matrix.cpp
    src/Math/Point3D/Point3D.cpp
    src/Math/Rotation3D/Rotation3D.cpp
    src/Math/Vector3D/Vector3D.cpp

    src/RayTracer/Camera.cpp
    src/RayTracer/Ray.cpp

    src/Utils/Writer/Writer.cpp
    src/Scene/Graphic/Graphic.cpp
    src/Utils/Parser/Parser.cpp
    src/Utils/Error/Error.cpp

    src/Light/ALight.cpp
    src/Light/LightBuilder/LightBuilder.cpp

    src/Primitives/APrimitive.cpp
    src/Primitives/PrimitiveBuilder/PrimitiveBuilder.cpp

    src/Utils/Factory/Factory.cpp
    src/Utils/Libso/Libso.cpp
    src/Utils/ObjLoader/ObjLoader.cpp

    src/BVH/BVHNode/BVHNode.cpp
    src/BVH/BoundingBox/BoundingBox.cpp
)

set_target_properties(${plugin_name} PROPERTIES
    PREFIX ""
    OUTPUT_NAME "${plugin_output_name}"

    LIBRARY_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/$<CONFIG>/plugins/${plugin_category}"
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/$<CONFIG>/plugins/${plugin_category}"
)

target_include_directories(plugin_scene PRIVATE
    ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(plugin_scene PRIVATE
    raytracer_libconfig
    raytracer_sfml
    ${CMAKE_DL_LIBS}
)

# =========================
# RayTracer executable
# =========================

add_executable(raytracer
    src/main.cpp
    src/CoreManager.cpp
)

target_include_directories(raytracer PRIVATE
    ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(raytracer PRIVATE
    raytracer_libconfig

    raytracer_math
    raytracer_core
    raytracer_primitives
    raytracer_lights
    raytracer_scene
    raytracer_bvh

    raytracer_error
    raytracer_factory
    raytracer_dynamic
    raytracer_objloader
    raytracer_parser
    raytracer_writer
)
