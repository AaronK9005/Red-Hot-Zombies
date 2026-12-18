#pragma once

#include "player.hpp"

#include "platform/input.hpp"

void Player::move(glm::vec2 const& direction)
{
    m_position += direction * m_speed;
}

void Player::baseUpdate(PlayerInput input, float dt)
{
    {
        glm::vec2 moveVec = input.moveDirection * dt;
        if (input.sprint && !m_isWindingDown)
        {
            moveVec *= Player::SPRINT_MOD;
            if (depleteStamina(dt) <= 0.0f)
            {
                m_isWindingDown = true;
            }
        }
        else
        {
            if (replenishStamina(dt) >= m_maxStamina * SPRINT_THRESHOLD_PERCENTAGE)
            {
                m_isWindingDown = false;
            }
        }

        move(moveVec);
    }

    lookAt(Input::getMousePos_world());
}