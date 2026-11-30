#pragma once

#include <glm/fwd.hpp>

#include "components/health.hpp"
#include "components/position.hpp"

struct Enemy : public PositionComponent, public HealthComponent
{
    static constexpr glm::vec3 baseColor{0.8f, 0.2f, 0.2f};
    static constexpr float size = 50.0f;

    int dmg = 10;
    float m_speed = 250.0f;
};