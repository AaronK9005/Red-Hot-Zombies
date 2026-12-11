#include "game.hpp"

#include <glad/gl.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "platform/input.hpp"
#include "timer.hpp"

Game::Game()
{

}

Game::~Game()
{

}

bool Game::init(const glm::ivec2& size)
{
    // m_data.player.m_position = glm::vec2(size) * 0.5f;

    return true;
}

PlayerInput Game::handleInput()
{
    PlayerInput input = {};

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

    {
        glm::vec2 moveVec = input.moveDirection * dt;
        if (input.sprint) moveVec *= Player::SPRINT_MOD;

        m_data.player.move(moveVec);
    }

    m_data.player.lookAt(Input::getMousePos_world());
    glm::vec2 faceDir = m_data.player.faceDir();

    if (input.fire)
    {
        m_data.bullets.emplace_back(
            m_data.player.m_position + faceDir * m_data.player.m_size / 2.f,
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
        m_data.enemies.emplace_back(player + glm::vec2(200.0f, 0.0f));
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