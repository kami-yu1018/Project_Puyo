#pragma once


class Game
{
protected:

	int puyo;
	int field[15][8];		//	フィールドの各マスの状態
	int cmb[15][8];			//	結合状況
	bool eraceList[30];		//	結合されているかを一時的に保存するためのリスト


public:
	void Initialize();	//	初期化処理
	void Update();		//	更新処理
	void Exit();		//	終了処理

	int CheckCombine(int x, int y, int pno, int cno);
};