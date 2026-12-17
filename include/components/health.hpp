#pragma once

struct HealthComponent
{
    static constexpr int DEFAULT = 100;

    int m_health = DEFAULT;
    int m_maxHealth = DEFAULT;

public:
    HealthComponent() = default;
    HealthComponent(int max);

    constexpr bool isDead() const { return m_health == 0; }
    int modify(int value); // returns post modify health
    int takeDamage(int dmg);
    void die() { m_health = 0; }
    void max() { m_health = m_maxHealth; }
    constexpr float percentage() const;
};