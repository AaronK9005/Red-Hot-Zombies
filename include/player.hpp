#pragma once

#include "components/health.hpp"
#include "components/position.hpp"
#include "components/stamina.hpp"

#include "player_input.hpp"

struct Player
: public PositionComponent
, public HealthComponent
, public StaminaComponent
{
    static constexpr float SPRINT_MOD = 2.f;
    static constexpr float SPRINT_THRESHOLD_PERCENTAGE = 0.05;

    float m_size = 50.0f;
    float m_speed = 200.0f;

    glm::vec3 m_color{0.1f, 1.0f, 0.6f};
    
    bool m_isWindingDown = false;

    void move(glm::vec2 const& direction);
    void baseUpdate(PlayerInput input, float dt);
};