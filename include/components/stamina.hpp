#pragma once

struct StaminaComponent
{
    struct Default
    {
        static constexpr float Value = 100.0f;
        static constexpr float ReplenishRate = 10.0f;
        static constexpr float DepleteRate = 20.0f;
    };

    using Df = Default;

    float m_stamina = Default::Value;
    float m_maxStamina = Default::Value;
    float m_replenishRate = Default::ReplenishRate;
    float m_depleteRate = Default::DepleteRate;

    StaminaComponent() = default;
    StaminaComponent(
        float max,
        float deplete = Default::DepleteRate,
        float replenish = Default::ReplenishRate
    );

    constexpr float staminaPercentage() const { return m_stamina / m_maxStamina; }
    constexpr bool staminaHasSome() const { return m_stamina > 0.0f; }
    // constexpr bool staminaHasAtLeast(float amount) const { return m_stamina >= amount; }
    constexpr bool staminaHasAtLeast(float percentage) const { return m_stamina >= m_maxStamina * percentage; }

    void resetStamina() { m_stamina = m_maxStamina; }
    float depleteStamina(float dt, float modifier = 1.0f);
    float replenishStamina(float dt, float modifier = 1.0f);
};