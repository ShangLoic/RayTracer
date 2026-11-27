/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** DirectionalLight
*/

#include "DirectionalLight.hpp"
#include "Utils/Platform/Platform.hpp"

Light::DirectionalLight::DirectionalLight(float intensity, Color color, Math::Vector3D vector) {
    setIntensity(intensity);
    setColor(color);
    setVector(vector);
}

Light::DirectionalLight::~DirectionalLight() {}

Color Light::DirectionalLight::calculateColor(DataHits dataHit, std::unique_ptr<BVHNode> &graph)
{
    // Vérifications préliminaires
    if (!graph)
        return BLACK;

    double intensity = getIntensity();
    Color accumulatedColor = getColor().normalize();
    Math::Point3D P = std::get<1>(dataHit);
    Math::Vector3D N = std::get<2>(dataHit).normalize(); // normale au point d'intersection
    Math::Vector3D L = -getVector(); // lumière venant de cette direction
    double dotNL = std::max(0.0, N.dot(L));
    
    if (dotNL <= 0)
        return BLACK;
        
    // Créer un rayon qui part du point d'intersection vers la lumière
    RayTracer::Ray shadowRay(P + N * EPSILON, L);
    
    // Vérifier si le rayon d'ombre traverse le BVH
    if (!graph->getBBox().hit(shadowRay))
        return accumulatedColor * (intensity * dotNL); // Pas d'ombre, pleine illumination

    // Parcours du BVH pour trouver les intersections d'ombre
    bool shadowDetected = false;
    std::stack<BVHNode*> nodesToVisit;
    nodesToVisit.push(graph.get());

    while (!nodesToVisit.empty() && !shadowDetected) {
        BVHNode* current = nodesToVisit.top();
        nodesToVisit.pop();
        
        if (!current || !current->getBBox().hit(shadowRay))
            continue;
            
        if (current->isLeaf()) {
            const auto& nodePrimitives = current->getPrimitives();
            for (const auto& primitive : nodePrimitives) {
                if (!primitive)
                    continue;

                DataHits hitData = primitive->hits(shadowRay);
                double distance = std::get<0>(hitData);
                
                if (distance > 0) {
                    double objTransparency = primitive->getTransparency();
                    
                    if (objTransparency <= 0) {
                        return BLACK;
                    }
                    
                    Color objColor = primitive->getColor().normalize();
                    
                    // Met à jour la couleur accumulée selon la transparence de l'objet
                    Color filteredLight;
                    filteredLight.setRed(accumulatedColor.getRed() * objColor.getRed());
                    filteredLight.setGreen(accumulatedColor.getGreen() * objColor.getGreen());
                    filteredLight.setBlue(accumulatedColor.getBlue() * objColor.getBlue());
                    
                    // Mélange la lumière filtrée et la lumière directe selon la transparence
                    accumulatedColor.setRed(filteredLight.getRed() * objTransparency + accumulatedColor.getRed() * (1 - objTransparency));
                    accumulatedColor.setGreen(filteredLight.getGreen() * objTransparency + accumulatedColor.getGreen() * (1 - objTransparency));
                    accumulatedColor.setBlue(filteredLight.getBlue() * objTransparency + accumulatedColor.getBlue() * (1 - objTransparency));
                    
                    shadowDetected = true;
                    
                    if (objTransparency < 0.1) {
                        return BLACK;
                    }
                }
            }
        } else {
            BVHNode* left = current->getLeft();
            BVHNode* right = current->getRight();

            if (left && right) {
                Math::Point3D rayOrigin = shadowRay.getOrigin();
                Math::Point3D leftCenter = {
                    (left->getBBox().getMin().getX() + left->getBBox().getMax().getX()) * 0.5,
                    (left->getBBox().getMin().getY() + left->getBBox().getMax().getY()) * 0.5,
                    (left->getBBox().getMin().getZ() + left->getBBox().getMax().getZ()) * 0.5
                };
                
                Math::Point3D rightCenter = {
                    (right->getBBox().getMin().getX() + right->getBBox().getMax().getX()) * 0.5,
                    (right->getBBox().getMin().getY() + right->getBBox().getMax().getY()) * 0.5,
                    (right->getBBox().getMin().getZ() + right->getBBox().getMax().getZ()) * 0.5
                };

                double distLeft = (leftCenter - rayOrigin).length();
                double distRight = (rightCenter - rayOrigin).length();

                if (distLeft > distRight) {
                    nodesToVisit.push(left);
                    nodesToVisit.push(right);
                } else {
                    nodesToVisit.push(right);
                    nodesToVisit.push(left);
                }
            } else {
                if (right)
                    nodesToVisit.push(right);
                if (left)
                    nodesToVisit.push(left);
            }
        }
    }
    
    // Applique le shading en tenant compte de l'intensité et de l'angle
    double finalIntensity = intensity * dotNL;
    
    // Applique l'intensité à la couleur
    Color pixel(
        accumulatedColor.getRed() * finalIntensity,
        accumulatedColor.getGreen() * finalIntensity,
        accumulatedColor.getBlue() * finalIntensity
    );
    
    return pixel;
}

extern "C"
{
    RAYTRACER_PLUGIN_EXPORT
    std::unique_ptr<Light::ILight> create_DirectionalLight()
    {
        return std::make_unique<Light::DirectionalLight>();
    }
}
