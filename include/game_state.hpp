#pragma once

enum class GameState
{
    None, Title, Playing, Pause, Win, Respawning
};

// namespace Respawning
// {
//     enum Stage
//     {
//         Fading,
//         Darkness,
//         Flash,
//         ToNormal
//     };

//     inline constexpr float duration[] = {
//         1.0f,
//         1.0f,
//         0.25f,
//         1.0f
//     };

//     inline float (*function)(float)[] = {
//         [](float percentage) -> float {
//             return percentage;
//         },
//     }

//     inline enum Stage stage;
//     inline float progressSeconds;
// }
