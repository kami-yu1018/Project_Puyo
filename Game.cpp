#include"Game.h"
#include"DxLib.h"
#include<time.h>

/// <summary>
/// 初期化処理
/// </summary>
void Game::Initialize()
{
	puyo = LoadGraph("puyo.png");	//	画像を読み込み

	//	画面データ配列を初期化
	//	壁＝５、空白＝-１
	for (int y = 0; y < 15; ++y)
	{
		for (int x = 0; x < 8; ++x)
		{
			if (x == 0 || x == 7 || y == 14)
				field[y][x] = 5;
			else
				field[y][x] = -1;
		}
	}
	//	ランダムの初期化
	srand((unsigned int)time(NULL));
	
	//	最初のぷよをランダムに設定
	pNext1 = rand() % 5; pNext2 = rand() % 5;
}

/// <summary>
///	更新処理
/// </summary>
void Game::Update()
{
	switch (status)
	{
	case NEXT:	//	ネクストぷよ出現
		px1 = 3; py1 = 1; px2 = 3; py2 = 0;	//	動かすぷよを初期位置にする
		pNo1 = pNext1; pNo2 = pNext2;		//	ネクストぷよから動かすぷよの種類を引継ぎ
		pNext1 = rand() % 5; pNext2 = rand() % 5;	//	ネクストぷよの再設定
		status = NORMAL;
		break;

	case NORMAL:	//	通常
		break;

	case FALL:	//	ぷよ落下
		break;

	case ERASE1:	//ぷよ消去前
		break;

	case ERASE2:	//	ぷよ消去中
	}
	

	

}


/// <summary>
/// 終了処理
/// </summary>
void Game::Exit()
{

}

/// <summary>
/// ぷよの結合チェック
/// </summary>
/// <param name="x"></param>
/// <param name="y"></param>
/// <param name="pno"></param>
/// <param name="cno"></param>
/// <returns></returns>
int Game::CheckCombine(int x, int y, int pno, int cno)
{
	//	調べようとする一のぷよの種類が違うまたはすでにチェック済みの場合、０を返す
	if (field[y][x] != pno || cmb[y][x] != 0)
		return 0;

	int cmbAm = 1;	//	ぷよ結合数

	cmb[y][x] = cno;	//	現在の結合番号を結合チェック配列にセット

	if (y > 0)	//	再起関数として関数を呼び出して上下左右を見る
	{
		cmbAm += CheckCombine(x, y - 1, pno, cno);
		cmbAm += CheckCombine(x + 1, y, pno, cno);
		cmbAm += CheckCombine(x, y + 1, pno, cno);
		cmbAm += CheckCombine(x - 1, y, pno, cno);
	}

	return cmbAm;
}