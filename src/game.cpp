#include "game.hpp"

#include <glad/gl.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "platform/input.hpp"
#include "timer.hpp"
#include "rng.hpp"

#pragma region |> lifetime <|
Game::Game()
{

}

Game::~Game()
{

}

bool Game::init(const glm::ivec2& size)
{
    return true;
}
#pragma endregion ---------------------------------

PlayerInput Game::handleInput()
{
    PlayerInput input = {};

    if (
        m_state == GameState::Respawning
    )
    {
        return input;
    }

    input.moveDirection.x = Input::isPressed(Key::D) - Input::isPressed(Key::A);
    input.moveDirection.y = Input::isPressed(Key::W) - Input::isPressed(Key::S);
    
    if (Input::justPressed(Mouse::LEFT)) input.fire = true;

    if (Input::isPressed(Key::SPACE)) input.sprint = true;

    if (Input::justPressed(Key::P)) input.togglePause = true;

    input.sanitize();

    return input;
}

void Game::update(const PlayerInput& input, float dt)
{
    if (input.togglePause) m_paused = !m_paused;
    if (m_paused) return;

    if (Player().isDead())
    {
        m_state = GameState::Respawning;
    }

    if (m_state == GameState::Respawning)
    {
        handleRespawning(dt);
        return;
    }

    // {
    //     glm::vec2 moveVec = input.moveDirection * dt;
    //     if (input.sprint) moveVec *= Player::SPRINT_MOD;

    //     m_data.player.move(moveVec);
    // }

    // m_data.player.lookAt(Input::getMousePos_world());
    player().baseUpdate(input, dt);
    glm::vec2 faceDir = Player().faceDir();

    if (input.fire)
    {
        m_data.bullets.emplace_back(
            Player().m_position + faceDir * Player().m_size / 2.f,
            faceDir,
            2.0f // lifetime in seconds
        );
    }

    updateBullets(dt);
    updateEnemies(dt);
    collideBulletsAndEnemies();
    eraseDeadBullets();
    eraseDeadEnemies();
    enemiesAttackPlayer();

    // repeatedlyPrintEnemyCount();
}

void Game::updateBullets(float dt)
{
    for (Bullet& bullet : m_data.bullets)
        bullet.update(dt);
}

void Game::updateEnemies(float dt)
{
    glm::vec2 player = m_data.player.m_position;
    
    static RepeatingTimer repTimer(seconds(1));
    if (repTimer.update())
    {
        float spawnDistance = getRandomInt(rng, 1'000, 1'500);
        glm::vec2 spawnDirection = getRandomUnitVec2(rng);

        m_data.enemies.emplace_back(
            player + spawnDirection * spawnDistance);
    }

    for (Enemy& enemy : m_data.enemies)
    {
        enemy.lookAt(player);

        enemy.m_cd_timer -= dt;
        
        glm::vec2 diff = player - enemy.m_position;
        if (glm::length(diff) < (Enemy::size + m_data.player.m_size) / 2) continue;

        enemy.m_position += enemy.faceDir() * enemy.m_speed * dt;
    }
}

void Game::collideBulletsAndEnemies()
{
    constexpr float collision_len2 = (Bullet::radius + Enemy::size / 2.0f) * (Bullet::radius + Enemy::size / 2.0f);

    for (Enemy& enemy : m_data.enemies)
    {
        if (enemy.isDead()) continue;

        for (Bullet& bullet : m_data.bullets)
        {
            if (!bullet.isAlive()) continue;

            glm::vec2 diff = bullet.m_position - enemy.m_position;
            float len2 = diff.x * diff.x + diff.y * diff.y;
            if (len2 <= collision_len2)
            {
                bullet.m_lifetime = 0.0f;
                enemy.die();
            }
        }
    }
}

void Game::eraseDeadBullets()
{
    std::erase_if(m_data.bullets, [](const Bullet& bullet){
        return !bullet.isAlive();
    }); 
}

void Game::eraseDeadEnemies()
{
    std::erase_if(m_data.enemies, [](const Enemy& enemy){
        return enemy.isDead();
    });
}

void Game::enemiesAttackPlayer()
{
    for (Enemy& enemy : m_data.enemies)
    {
        float distance = glm::length(
            Player().m_position - enemy.m_position
        ) - (Player().m_size + enemy.size) / 2;

        if (enemy.canAttack(distance))
        {
            enemy.attack(player());
        }
    }
}

void Game::handleRespawning(float dt)
{
    if (!Player().isDead())
    {
        m_respawnProgress = 0.0f;
        m_state = GameState::Playing;
    }
    
    float& progress = m_respawnProgress;

    static constexpr float blood_th = 0.25f;
    static constexpr float fading_th = blood_th + 1.0f;
    static constexpr float darkness_th = fading_th + 1.0f;
    static constexpr float flash_th = darkness_th + 0.25f;
    static constexpr float toNormal_th = flash_th + 1.0f;

    progress += dt;

    if (progress < blood_th)
    {
        m_respawnColorFilter = glm::vec3(1.0f, 0.0f, 0.0f);
        constexpr float bloodDuration = blood_th;
        m_respawnColorAlpha = progress / bloodDuration;
    } else
    if (progress < fading_th)
    {
        m_respawnColorFilter = glm::vec3(0.0f);
        constexpr float fadingDuration = fading_th - blood_th;
        m_respawnColorAlpha = (progress - blood_th) / fadingDuration;
    } else
    if (progress < darkness_th)
    {
        m_respawnColorFilter = glm::vec3(0.0f);
        m_respawnColorAlpha = 1.0f;
    } else
    if (progress < flash_th)
    {
        m_respawnColorFilter = glm::vec3(1.0f);
        constexpr float flashDuration = flash_th - darkness_th;
        m_respawnColorAlpha = (progress - darkness_th) / flashDuration;
    } else
    if (progress < toNormal_th)
    {
        m_respawnColorFilter = glm::vec3(0.0f);
        constexpr float toNormalDuration = toNormal_th - flash_th;
        m_respawnColorAlpha = (progress - flash_th) / toNormalDuration;
    }
    else
    {
        m_data = {};
        m_state = GameState::Playing;
        m_respawnProgress = 0.0f;
        // m_respawnColorAlpha = 0.0f;
    }
}

void Game::repeatedlyPrintPlayerPos() const
{
    static RepeatingTimer repTimer(milliseconds(500));

    if (repTimer.update())
    {
        std::cout << std::format("player: ({},{})\n", m_data.player.m_position.x, m_data.player.m_position.y);
    }
}

void Game::repeatedlyPrintEnemyCount() const
{
    static RepeatingTimer repTimer(milliseconds(500));

    if (repTimer.update())
    {
        std::cout << std::format("enemies: {}\n", m_data.enemies.size());
    }
}