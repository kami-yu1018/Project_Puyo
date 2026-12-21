#pragma once

#include"PuyoSystem.h"

class Game
{
	PuyoSystem playerSys;
	PuyoSystem npcSys;

public:
	void Initialize();	//	‰Šú‰»ˆ—
	void Update();		//	XVˆ—
	void Exit();		//	I—¹ˆ—

};