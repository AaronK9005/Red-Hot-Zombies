#pragma once

struct HealthComponent;

// #include "./position.hpp"

struct BasicAttack
{
    int m_dmg = 10;
    float m_cooldown = 1.0f;
    float m_cd_timer = 0.0f;
    float m_range = 30.0f;

public:
    BasicAttack() = default;
    BasicAttack(int dmg, float range, float cooldown = 1.0f) : m_dmg(dmg), m_cooldown(cooldown), m_range(range) {}

    bool canAttack(float distance) const { return m_cd_timer <= 0.0f && distance <= m_range; }
    void attack(HealthComponent& hp);
};