/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** StandardValue
*/

/* ---------------------------------- Color --------------------------------- */

#define RED Color(255, 0, 0)
#define GREEN Color(0, 255, 0)
#define BLUE Color(0, 0, 255)
#define WHITE Color(255, 255, 255)
#define BLACK Color (0, 0, 0)

/* ------------------------------- Image Size ------------------------------- */

#define WIDTH 1920
#define HEIGHT 1080

/* ---------------------------------- Math ---------------------------------- */

#define PI 3.14159265359
#define EPSILON 1e-4

/* --------------------------------- Camera --------------------------------- */

#define DEFAULT_CAMERA_ORIGIN Math::Point3D(0, 0, 0)
#define DEFAULT_CAMERA_RESOLUTION std::make_pair(400, 400)
#define DEFAULT_CAMERA_FOV 90
#define DEFAULT_CAMERA_VECTOR_U Math::Vector3D(0, 0, 0)
#define DEFAULT_CAMERA_VECTOR_V Math::Vector3D(0, 1, 0)
#define DEFAULT_CAMERA_VECTOR_W Math::Vector3D(0, 0, 0)

#define DEFAULT_MOVEMENT_VALUE 0.1

/* -------------------------------- Position -------------------------------- */

#define ORIGIN_POSITION Math::Point3D(0, 0, 0)
#define ORIGIN_VECTOR Math::Vector3D(0, 0, 0)

/* ---------------------------------- SFML ---------------------------------- */

#define ICON_PATH "Images/Icon.jpg"
#define ICON_WIDTH 1200
#define ICON_HEIGHT 675
#define BITS_PER_PIX 32

/* --------------------------------- Threads -------------------------------- */

#define THREAD_NUMBER 8

#define SEUIL 2
