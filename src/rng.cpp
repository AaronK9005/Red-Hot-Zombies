#include "rng.hpp"

#include <cmath>

// float in[min, max)
float getRandomFloat(std::ranlux24_base &rng, float min, float max)
{
    std::uniform_real_distribution<float> dist(min, max);
    return dist(rng);
}
float getRandomFloat(std::ranlux24_base &rng, glm::vec2 bounds)
{
    std::uniform_real_distribution<float> dist(bounds.x, bounds.y);
    return dist(rng);
}

// int in [min, max]
int getRandomInt(std::ranlux24_base &rng, int min, int max)
{
    std::uniform_int_distribution<int> dist(min, max);
    return dist(rng);
}
int getRandomInt(std::ranlux24_base &rng, glm::ivec2 bounds)
{
    std::uniform_real_distribution<float> dist(bounds.x, bounds.y);
    return dist(rng);
}

glm::vec2 getRandomUnitVec2(std::ranlux24_base &rng)
{
    std::uniform_real_distribution<float> dist(0.0f, glm::two_pi<float>());
    float rad = dist(rng);

    return {
        cosf(rad),
        sinf(rad)
    };
}
glm::vec2 getRandomVec2(std::ranlux24_base &rng, float min, float max)
{
    std::uniform_real_distribution<float> dist(min, max);
    return {
        dist(rng),
        dist(rng)
    };
}

bool getRandomChance(std::ranlux24_base &rng, float chance)
{
    float dice = getRandomFloat(rng, 0.0f, 1.0f);
    return dice <= chance;
}