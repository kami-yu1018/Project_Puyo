#pragma once
#include<time.h>

class PuyoSystem
{
	int puyo;
	int field[15][8];		//	フィールドの各マスの状態
	int cmb[15][8];			//	結合状況
	bool eraceList[30];		//	結合されているかを一時的に保存するためのリスト

	int pNext1, pNext2;	//	ネクスト
	int pNo1, pNo2;		//	今出ているぷよ
	int px1, py1, px2, py2;	//	ぷよの座標

	bool overFlag = false;	//	ゲームオーバーのフラグ
	int score = 0;			//スコア

	int rpt = 0;				//	ぷよを動かす速さ
	int downTime = 1000;		//	強制落下時間
	int downCount;			//	カウンタ

	int rensa = 0;	//	連鎖数を入れるよう変数

	bool isCPU = false;
	int cpuTime = 0;
	int cpuTargetX = 3;
	int cpuTargetY = 0;
	int drawX = 0;
	void DecideCPU();
	int DropY(int copy[15][8], int x);
	int CountConnect(int copy[15][8], int x, int y, int pno);
	int HeightPenalty(int copy[15][8]);

	time_t nowTime;

	enum
	{
		NEXT,		//	ネクストぷよが出現する
		NORMAL,		//	ぷよが自由に動く
		FALL,		//	落下中
		ERASE1,		//	ぷよが全部落下して結合チェック
		ERASE2,		//	ぷよが消えている最中
	}
	status = NEXT;

public:
	void Initialize(bool cpu,int offsetX);	//	初期化処理
	void Update();		//	更新処理
	void Exit();		//	終了処理

	void Draw();		//	描画処理

	int CheckCombine(int x, int y, int pno, int cno);
	bool CheckGameOver();
};

