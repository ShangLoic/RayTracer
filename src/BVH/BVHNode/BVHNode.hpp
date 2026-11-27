/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** BVHNode
*/

#ifndef BVHNODE_HPP_
#define BVHNODE_HPP_

#include <vector>
#include <memory>
#include <utility>
#include "../../Primitives/IPrimitive.hpp"
#include "../BoundingBox/BoundingBox.hpp"

class BVHNode {
    public:
        BVHNode() = default;
        BVHNode(std::vector<std::shared_ptr<Primitive::IPrimitive>> primitives);
        ~BVHNode();

        void setBVHNode(std::vector<std::shared_ptr<Primitive::IPrimitive>> primitives);

        void buildBVH(std::vector<std::shared_ptr<Primitive::IPrimitive>> primitives);

        BoundingBox getBBox() const;
        void setBBox(BoundingBox bbox);

        BVHNode* getLeft() const;
        BVHNode* getRight() const;

        void setRight(std::unique_ptr<BVHNode> node);
        void setLeft(std::unique_ptr<BVHNode> node);

        const std::vector<std::shared_ptr<Primitive::IPrimitive>> &getPrimitives() const;
        void setPrimitives(std::vector<std::shared_ptr<Primitive::IPrimitive>> primitives);

        bool isLeaf() const;
    protected:
    private:
        BoundingBox _bbox;
        std::unique_ptr<BVHNode> _left;
        std::unique_ptr<BVHNode> _right;
        std::vector<std::shared_ptr<Primitive::IPrimitive>> _primitives;
};

#endif /* !BVHNODE_HPP_ */