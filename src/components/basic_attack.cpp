#include "components/basic_attack.hpp"

#include "components/health.hpp"

void BasicAttack::attack(HealthComponent& hp)
{
    if (isOnCooldown()) return;

    m_cd_timer = m_cooldown;
    hp.takeDamage(m_dmg);
}