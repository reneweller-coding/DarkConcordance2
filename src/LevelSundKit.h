/**
 * @file LevelSundKit.h
 * @brief   The colours of Sund's houses (LevelPilot.cpp, LevelDockers.cpp, LevelHanse.cpp, LevelInspect.cpp): enamelled
 *          steel in deep green, wine red and cream, brass fittings, rubber, canvas and rope.
 * @author  Rene Weller
 */
#pragma once

#include <raylib.h>

namespace spaceopera::sund
{

inline constexpr Color Jade = { 52, 106, 90, 255 }, JadeDark = { 30, 66, 58, 255 }, Wine = { 120, 42, 52, 255 };
inline constexpr Color Cream = { 208, 198, 166, 255 }, Brass = { 194, 152, 76, 255 }, Rubber = { 30, 32, 34, 255 };
inline constexpr Color Slate = { 74, 84, 92, 255 }, Night = { 32, 36, 44, 255 }, Canvas = { 156, 144, 114, 255 };
inline constexpr Color Rope = { 164, 138, 94, 255 }, Blue = { 54, 92, 142, 255 }, Signal = { 232, 176, 52, 255 };
inline constexpr Color White = { 224, 226, 220, 255 }, Crimson = { 176, 54, 44, 255 }, Copper = { 172, 100, 62, 255 };

}   // namespace spaceopera::sund
