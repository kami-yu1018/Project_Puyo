#include"Game.h"
#include"DxLib.h"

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
}

/// <summary>
///	更新処理
/// </summary>
void Game::Update()
{
	static int pNext1, pNext2;	//	ネクスト
	static int pNo1, pNo2;		//	今出ているぷよ
	static int px1, py1, px2, py2;	//	ぷよの座標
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