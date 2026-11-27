/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** BVHNode
*/

#include "BVHNode.hpp"

BVHNode::BVHNode(std::vector<std::shared_ptr<Primitive::IPrimitive>> primitives) {
    if (primitives.size() <= SEUIL) {
        _primitives = primitives;
        _bbox = BoundingBox::calculateBBox(primitives);
        return;
    }
    buildBVH(primitives);
}

BVHNode::~BVHNode() {
}

void BVHNode::buildBVH(std::vector<std::shared_ptr<Primitive::IPrimitive>> primitives) {
    if (primitives.empty())
        return;

    _bbox = BoundingBox::calculateBBox(primitives);

    if (primitives.size() <= SEUIL) {
        _primitives = primitives;
        return;
    }

    Math::Vector3D extent = _bbox.getMax() - _bbox.getMin();
    int axis = 0;
    if (extent.getY() > extent.getX())
        axis = 1;
    if (extent.getZ() > extent.getY() && extent.getZ() > extent.getX())
        axis = 2;

    switch (axis) {
        case 0:
            std::sort(primitives.begin(), primitives.end(), BoundingBox::compareAxisX);
            break;
        case 1:
            std::sort(primitives.begin(), primitives.end(), BoundingBox::compareAxisY);
            break;
        case 2:
            std::sort(primitives.begin(), primitives.end(), BoundingBox::compareAxisZ);
            break;
    }

    auto mid = primitives.size() / 2;
    std::vector<std::shared_ptr<Primitive::IPrimitive>> gauche(primitives.begin(), primitives.begin() + mid);
    std::vector<std::shared_ptr<Primitive::IPrimitive>> droite(primitives.begin() + mid, primitives.end());

    if (gauche.empty() || droite.empty()) {
        _primitives = primitives;
        return;
    }

    _left = std::make_unique<BVHNode>(gauche);
    _right = std::make_unique<BVHNode>(droite);
}

void BVHNode::setBVHNode(std::vector<std::shared_ptr<Primitive::IPrimitive>> primitives) {
    if (primitives.empty())
        return;

    if (primitives.size() <= SEUIL) {
        _primitives = primitives;
        _bbox = BoundingBox::calculateBBox(primitives);
        return;
    }
    buildBVH(primitives);
}

BoundingBox BVHNode::getBBox() const {
    return _bbox;
}

void BVHNode::setBBox(BoundingBox bbox) {
    _bbox = bbox;
}

BVHNode *BVHNode::getLeft() const {
    return _left.get();
}

BVHNode *BVHNode::getRight() const {
    return _right.get();
}

void BVHNode::setLeft(std::unique_ptr<BVHNode> left) {
    _left = std::move(left);
}

void BVHNode::setRight(std::unique_ptr<BVHNode> right) {
    _right = std::move(right);
}

const std::vector<std::shared_ptr<Primitive::IPrimitive>> &BVHNode::getPrimitives() const {
    return _primitives;
}

void BVHNode::setPrimitives(std::vector<std::shared_ptr<Primitive::IPrimitive>> primitives) {
    _primitives = primitives;
}

bool BVHNode::isLeaf() const {
    return !_primitives.empty();
}