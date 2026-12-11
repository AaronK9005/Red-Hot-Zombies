#pragma once

#include <concepts>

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

    bool isOffCooldown() const { return m_cd_timer <= 0.0f; }
    bool isOnCooldown() const { return m_cd_timer > 0.0f; }
    float cooldownPercentage() const { return m_cd_timer > 0.0f ? m_cd_timer / m_cooldown : 0.0f; }
    bool canAttack(float distance) const { return m_cd_timer <= 0.0f && distance <= m_range; }
    void attack(HealthComponent& hp);

    template <typename T>
    void attack(T& entity)
    {
        if (isOnCooldown()) return;
        m_cd_timer = m_cooldown;

        if constexpr (std::derived_from<T, HealthComponent>)
        {
            entity.takeDamage(m_dmg);
        }
        else if constexpr (requires (T t) {
            requires std::is_base_of_v<
                HealthComponent,
                std::remove_cvref_t<decltype(t.health)>
                >;
        })
        {
            entity.health.takeDamage(m_dmg);
        }
    }
};