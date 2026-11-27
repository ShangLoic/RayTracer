/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** PointLight
*/

#include "PointLight.hpp"
#include "Utils/Platform/Platform.hpp"

Light::PointLight::PointLight(float intensity, Color color, Math::Point3D origin) {
    setIntensity(intensity);
    setColor(color);
    setOrigin(origin);
}

Light::PointLight::~PointLight() {}

Color Light::PointLight::calculateColor(DataHits dataHit, std::unique_ptr<BVHNode> &graph)
{
    if (!graph)
        return BLACK;

    double intensity = getIntensity();
    Color lightColor = getColor().normalize(); // Couleur de la lumière
    Color accumulatedColor = getColor().normalize();
    Math::Point3D P = std::get<1>(dataHit);
    Math::Point3D lightPos = getOrigin();
    Math::Vector3D N = std::get<2>(dataHit).normalize(); // normale au point d'intersection
    Math::Vector3D L = (lightPos - P).normalize(); // vecteur de la lumière au point
    double dotNL = std::max(0.0, N.dot(L));
    double lightDistance = (lightPos - P).length();
    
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
                    filteredLight.setRed(lightColor.getRed() * objColor.getRed());
                    filteredLight.setGreen(lightColor.getGreen() * objColor.getGreen());
                    filteredLight.setBlue(lightColor.getBlue() * objColor.getBlue());
                    
                    // Mélange la lumière filtrée et la lumière directe selon la transparence
                    lightColor.setRed(filteredLight.getRed() * objTransparency + lightColor.getRed() * (1 - objTransparency));
                    lightColor.setGreen(filteredLight.getGreen() * objTransparency + lightColor.getGreen() * (1 - objTransparency));
                    lightColor.setBlue(filteredLight.getBlue() * objTransparency + lightColor.getBlue() * (1 - objTransparency));
                    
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
    
    // Calculer l'atténuation basée sur la distance
    double attenuation = 1 / (1 + 0.004 * lightDistance);
    
    // Applique le shading et l'atténuation
    intensity = intensity * dotNL * attenuation;
    
    // Applique l'intensité à la couleur
    Color pixel(
        lightColor.getRed() * intensity,
        lightColor.getGreen() * intensity,
        lightColor.getBlue() * intensity
    );
    
    return pixel;
}

extern "C"
{
    RAYTRACER_PLUGIN_EXPORT
    std::unique_ptr<Light::ILight> create_PointLight()
    {
        return std::make_unique<Light::PointLight>();
    }
}
