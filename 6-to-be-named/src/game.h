
#ifndef UNITY_BUILD
#include "shared.h"
#endif

#pragma once

void GameInit();

void GameTick(f64 dt, GameInput* input);

Vec2 GameScreenToWorld2D(Vec2 pos_screen);

LCORE i32 GameGetUpdateTicksThisFrame();
