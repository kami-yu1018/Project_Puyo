#pragma once

class Game
{
protected:

	int puyo[5];
	int field[15][8];		//	フィールドの各マスの状態
	int cmd[15][8];			//	結合状況
	bool eraceList[30];		//	結合されているかを一時的に保存するためのリスト



public:

};