/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Platform
*/

#pragma once

#ifdef _WIN32
    #define RAYTRACER_PLUGIN_EXPORT __declspec(dllexport)
#else
    #define RAYTRACER_PLUGIN_EXPORT
#endif
