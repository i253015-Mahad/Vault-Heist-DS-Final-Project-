#pragma once
#include "../gui/Renderer.h"

class Game {
public:
	void LevelDescription(Renderer* c);
	void LevelGenerator4(Renderer* c);
	void pauseMenu();
	void won();
	void lost();
};