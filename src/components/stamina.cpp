#include "components/stamina.hpp"

StaminaComponent::StaminaComponent(float max, float deplete, float replenish)
: m_stamina(max), m_maxStamina(max), m_depleteRate(deplete), m_replenishRate(replenish) {}

float StaminaComponent::depleteStamina(float dt, float modifier)
{
    m_stamina -= m_depleteRate * dt * modifier;
    if (m_stamina < 0.0f)
    {
        m_stamina = 0.0f;
    }

    return m_stamina;
}

float StaminaComponent::replenishStamina(float dt, float modifier)
{
    m_stamina += m_replenishRate * dt * modifier;
    if (m_stamina > m_maxStamina)
    {
        m_stamina = m_maxStamina;
    }

    return m_stamina;
}