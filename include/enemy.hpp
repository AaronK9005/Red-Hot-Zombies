#pragma once

#include <glm/fwd.hpp>

#include "components/health.hpp"
#include "components/position.hpp"
#include "components/basic_attack.hpp"

struct Player;

struct Enemy : public PositionComponent, public HealthComponent, public BasicAttack
{
    static constexpr glm::vec3 baseColor{0.2f, 0.2f, 0.2f};
    static constexpr float size = 50.0f;

    float m_speed = 250.0f;

    int dmg = 10;
    float attack_timer = 0.0f;
    static constexpr float attack_cooldown = 1.0f;

    Enemy(glm::vec2 const& pos) : PositionComponent(pos) {}

    void tryAttack(Player& player);
};