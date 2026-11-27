##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## Makefile raytracer optimisé
##

CXX = g++
CXXFLAGS = -std=c++17 -g3 -fPIC -I./src -O3 -march=native
LDFLAGS = -shared -lsfml-graphics -lsfml-window -lsfml-system -O3 -march=native
LDFLAGS_MAIN = -ldl -lconfig++ -L./plugins -Wl,-rpath=./plugins -lsfml-graphics -lsfml-window -lsfml-system --coverage -O3 -march=native

NAME = raytracer

ALL_SRC := $(shell find src -name '*.cpp')
EXCLUDED_SRC := $(shell find src/Primitives/Plugins/*/*.cpp src/Light/Plugins/*/*.cpp src/Scene/*.cpp src/Scene/**/*.cpp)
SRC := $(filter-out $(EXCLUDED_SRC), $(ALL_SRC))

OBJ := $(SRC:.cpp=.o)

MATH_SRC := $(wildcard src/Math/*/*.cpp src/Math/*.cpp)
MATH_OBJ := $(MATH_SRC:.cpp=.o)

RAYTRACER_SRC := $(wildcard src/RayTracer/*.cpp)
RAYTRACER_OBJ := $(RAYTRACER_SRC:.cpp=.o)

PRIMITIVE_COMMON_SRC := src/Primitives/APrimitive.cpp
PRIMITIVE_COMMON_OBJ := $(PRIMITIVE_COMMON_SRC:.cpp=.o)

LIGHT_COMMON_SRC := src/Light/ALight.cpp
LIGHT_COMMON_OBJ := $(LIGHT_COMMON_SRC:.cpp=.o)

WRITER_SRC := $(wildcard src/Utils/Writer/*.cpp)
WRITER_OBJ := $(WRITER_SRC:.cpp=.o)

PRIMITIVE_LIBS = DoubleCone InfiniteDoubleCone InfiniteCone Cone Cylinder InfiniteCylinder Plane Sphere Disk Triangle
PRIMITIVE_SO := $(addprefix plugins/primitives/,$(addsuffix .so, $(PRIMITIVE_LIBS)))

LIGHT_LIBS = AmbientLight DirectionalLight PointLight
LIGHT_SO := $(addprefix plugins/lights/,$(addsuffix .so, $(LIGHT_LIBS)))

SCENE_LIBS = Scene
SCENE_SO := $(addprefix plugins/scenes/,$(addsuffix .so, $(SCENE_LIBS)))

PLUGIN_DIRS = plugins/primitives plugins/lights plugins/scenes

TRIANGLE_SRC := src/Primitives/Plugins/Triangle/Triangle.cpp
TRIANGLE_OBJ := $(TRIANGLE_SRC:.cpp=.o)

all: $(NAME) $(PLUGIN_DIRS) plugins

core: $(NAME)

plugins: $(PRIMITIVE_SO) $(LIGHT_SO) $(SCENE_SO)

$(PLUGIN_DIRS):
	mkdir -p $@

$(NAME): $(OBJ) $(TRIANGLE_OBJ)
	$(CXX) $^ -o $@ $(LDFLAGS_MAIN)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

plugins/scenes/Scene.so: src/Scene/Scene.cpp src/Math/*/*.cpp src/Math/*.cpp src/RayTracer/*.cpp src/Utils/Writer/*.cpp src/Scene/Graphic/*.cpp src/Utils/Parser/*.cpp src/Utils/Error/*.cpp src/Light/*.cpp src/Light/LightBuilder/*.cpp src/Primitives/*.cpp src/Primitives/PrimitiveBuilder/*.cpp src/Utils/Factory/*.cpp src/Utils/Libso/*.cpp src/Utils/ObjLoader/*.cpp src/BVH/BVHNode/BVHNode.cpp src/BVH/BoundingBox/BoundingBox.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

plugins/primitives/Cone.so: src/Primitives/Plugins/Cone/Cone.cpp src/Primitives/APrimitive.cpp src/Math/*/*.cpp src/Math/*.cpp src/RayTracer/*.cpp src/BVH/BVHNode/BVHNode.cpp src/BVH/BoundingBox/BoundingBox.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

plugins/primitives/Triangle.so: src/Primitives/Plugins/Triangle/Triangle.cpp src/Primitives/APrimitive.cpp src/Math/*/*.cpp src/Math/*.cpp src/RayTracer/*.cpp src/BVH/BVHNode/BVHNode.cpp src/BVH/BoundingBox/BoundingBox.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

plugins/primitives/InfiniteCone.so: src/Primitives/Plugins/InfiniteCone/InfiniteCone.cpp src/Primitives/APrimitive.cpp src/Math/*/*.cpp src/Math/*.cpp src/RayTracer/*.cpp src/BVH/BVHNode/BVHNode.cpp src/BVH/BoundingBox/BoundingBox.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

plugins/primitives/InfiniteDoubleCone.so: src/Primitives/Plugins/InfiniteDoubleCone/InfiniteDoubleCone.cpp src/Primitives/APrimitive.cpp src/Math/*/*.cpp src/Math/*.cpp src/RayTracer/*.cpp src/BVH/BVHNode/BVHNode.cpp src/BVH/BoundingBox/BoundingBox.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

plugins/primitives/Disk.so: src/Primitives/Plugins/Disk/Disk.cpp src/Primitives/APrimitive.cpp src/Math/*/*.cpp src/Math/*.cpp src/RayTracer/*.cpp src/BVH/BVHNode/BVHNode.cpp src/BVH/BoundingBox/BoundingBox.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

plugins/primitives/DoubleCone.so: src/Primitives/Plugins/DoubleCone/DoubleCone.cpp src/Primitives/APrimitive.cpp src/Math/*/*.cpp src/Math/*.cpp src/RayTracer/*.cpp src/BVH/BVHNode/BVHNode.cpp src/BVH/BoundingBox/BoundingBox.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

plugins/primitives/Cylinder.so: src/Primitives/Plugins/Cylinder/Cylinder.cpp src/Primitives/APrimitive.cpp src/Math/*/*.cpp src/Math/*.cpp src/RayTracer/*.cpp src/BVH/BVHNode/BVHNode.cpp src/BVH/BoundingBox/BoundingBox.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

plugins/primitives/InfiniteCylinder.so: src/Primitives/Plugins/InfiniteCylinder/InfiniteCylinder.cpp src/Primitives/APrimitive.cpp src/Math/*/*.cpp src/Math/*.cpp src/RayTracer/*.cpp src/BVH/BVHNode/BVHNode.cpp src/BVH/BoundingBox/BoundingBox.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

plugins/primitives/Plane.so: src/Primitives/Plugins/Plane/Plane.cpp src/Primitives/APrimitive.cpp src/Math/*/*.cpp src/Math/*.cpp src/RayTracer/*.cpp src/BVH/BVHNode/BVHNode.cpp src/BVH/BoundingBox/BoundingBox.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

plugins/primitives/Sphere.so: src/Primitives/Plugins/Sphere/Sphere.cpp src/Primitives/APrimitive.cpp src/Math/*/*.cpp src/Math/*.cpp src/RayTracer/*.cpp src/BVH/BVHNode/BVHNode.cpp src/BVH/BoundingBox/BoundingBox.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

plugins/lights/AmbientLight.so: src/Light/Plugins/AmbientLight/AmbientLight.cpp src/Light/ALight.cpp src/Math/*/*.cpp src/Math/*.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

plugins/lights/DirectionalLight.so: src/Light/Plugins/DirectionalLight/DirectionalLight.cpp src/Light/ALight.cpp src/Math/*/*.cpp src/Math/*.cpp  src/Primitives/*/*.cpp src/Primitives/*.cpp src/RayTracer/*.cpp src/BVH/BVHNode/BVHNode.cpp src/BVH/BoundingBox/BoundingBox.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

plugins/lights/PointLight.so: src/Light/Plugins/PointLight/PointLight.cpp src/Light/ALight.cpp src/Math/*/*.cpp src/Math/*.cpp  src/Primitives/*/*.cpp src/Primitives/*.cpp src/RayTracer/*.cpp src/BVH/BVHNode/BVHNode.cpp src/BVH/BoundingBox/BoundingBox.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

TEST_NAME := unittests
TESTS := $(wildcard tests/*.cpp)
TESTS_OBJ := $(TESTS:.cpp=.o)
TESTABLE_SRC := $(wildcard src/Math/*.cpp src/Math/*/*.cpp)
TESTABLE_OBJ := $(TESTABLE_SRC:.cpp=.o)

CRITERION_FLAGS := -lcriterion --coverage
SFML_FLAGS := -lsfml-graphics -lsfml-window -lsfml-system

tests_run: CXXFLAGS += -fPIC -I./src -g3
tests_run: $(TESTABLE_OBJ) $(TESTS_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $(TEST_NAME) $(CRITERION_FLAGS) $(SFML_FLAGS)
	./$(TEST_NAME)

fast: fclean
	$(MAKE) -j$(shell nproc)

clean:
	rm -f $(OBJ) $(MATH_OBJ) $(find src/Primitives/Plugins -maxdepth 2 -type f | sortOBJ) $(PRIMITIVE_COMMON_OBJ) $(LIGHT_COMMON_OBJ) $(WRITER_OBJ) $(TRIANGLE_OBJ) $(TESTS_OBJ) $(TEST_NAME) tests/*.gcda tests/*.gcno $(shell find src -name '*.gcda') $(shell find src -name '*.gcno') coverage_report coverage.info coverage_filtered.info

fclean: clean
	rm -f $(NAME)
	rm -rf plugins/*

re: fclean all

.PHONY: all plugins clean fclean re coverage tests_run $(PLUGIN_DIRS)