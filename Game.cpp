#include"Game.h"
#include<random>

/// <summary>
/// ‰Šú‰»ˆ—
/// </summary>
void Game::Initialize()
{
	srand((unsigned int)time(NULL));
	playerSys.Initialize(false,0);
	npcSys.Initialize(true, 400);
}

/// <summary>
///	XVˆ—
/// </summary>
void Game::Update()
{
	playerSys.Update();
	npcSys.Update();
}

/// <summary>
/// I—¹ˆ—
/// </summary>
void Game::Exit()
{
	playerSys.Exit();
}

