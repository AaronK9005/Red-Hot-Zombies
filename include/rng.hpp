#pragma once

#include <random>
#include <glm/fwd.hpp>

// float in[min, max)
float getRandomFloat(std::ranlux24_base &rng, float min, float max);
float getRandomFloat(std::ranlux24_base &rng, glm::vec2 bounds);

// int in [min, max]
int getRandomInt(std::ranlux24_base &rng, int min, int max);
int getRandomInt(std::ranlux24_base &rng, glm::ivec2 bounds);

glm::vec2 getRandomUnitVec2(std::ranlux24_base &rng);
glm::vec2 getRandomVec2(std::ranlux24_base &rng, float min, float max);

bool getRandomChance(std::ranlux24_base &rng, float chance);