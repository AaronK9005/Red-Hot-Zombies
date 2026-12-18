#pragma once

#include "pch.hpp"

#include "player_input.hpp"
#include "game_data.hpp"
#include "game_state.hpp"

// ranlux24_base
#include <random>

struct Game
{
    GameState m_state = GameState::Playing;

    GameData m_data{};

    bool m_paused = false;

    float m_respawnProgress = 0.0f;
    glm::vec3 m_respawnColorFilter{0.0f};
    float m_respawnColorAlpha = 0.0f;

    std::ranlux24_base rng{ std::random_device{}()};

    Game();
    ~Game();

    bool init(const glm::ivec2& size);
    PlayerInput handleInput();
    void update(const PlayerInput& input, float dt);
private:
    void updateBullets(float dt);
    void updateEnemies(float dt);
    void collideBulletsAndEnemies();
    void eraseDeadBullets();
    void eraseDeadEnemies();
    void enemiesAttackPlayer();

    void handleRespawning(float dt);

    Player& player() { return m_data.player; }
    const Player& Player() const { return m_data.player; }

    void repeatedlyPrintPlayerPos() const;
    void repeatedlyPrintEnemyCount() const;
};