#pragma once

#include "./position.hpp"

struct Space : public PositionComponent
{
    enum Shape {
        Circle,
        Square
    };

    Shape m_shape = Circle;
    float m_size = 50.f;

public:
    Space() = default;
    Space(Shape shape, float size) : m_shape(shape), m_size(size) {}

    bool contains() const;
    bool overlaps(Space const& other) const;
};