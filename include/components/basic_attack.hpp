#pragma once

struct HealthComponent;

#include "./position.hpp"

struct BasicAttack : public PositionComponent
{
    int m_dmg = 10;
    float m_cooldown = 1.0f;
    float m_cd_timer = 0.0f;
    float m_range = 30.0f;

public:
    bool canAttack(PositionComponent const& position) const { m_cd_timer <= 0.0f; }
    void attack(HealthComponent& hp);
};