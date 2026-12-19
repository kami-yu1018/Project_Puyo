#include"Game.h"
#include"main.h"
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
	//	ランダムの初期化
	srand((unsigned int)time(NULL));
	
	//	最初のぷよをランダムに設定
	pNext1 = rand() % 5; pNext2 = rand() % 5;

	nowTime = time(NULL);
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
		//	仮の座標にぷよの座標を入れておく
		int kx1 = px1;
		int ky1 = py1;
		int kx2 = px2;
		int ky2 = py2;

		//	カーソルキーとスペースキーの値をよみとり年数に確定
		bool keyLeft =CheckHitKey(KEY_INPUT_LEFT);
		bool keyRight = CheckHitKey(KEY_INPUT_RIGHT);
		bool keyUp = CheckHitKey(KEY_INPUT_UP);
		bool keyDown = CheckHitKey(KEY_INPUT_DOWN);

		//	カーソルの舌を押したとき、時間による嬌声落下などでぷよが落下中ならtrueになるフラグ
		bool flag = false;

		//	スペースキーが押されている場合、仮のぷよ座標を回転
		if (PushHitKey(KEY_INPUT_SPACE))
		{
			if (kx2 > kx1)
			{
				kx2 = kx1;
				ky2 = ky1 + 1;
			}
			else if (kx2 < kx1)
			{
				kx2 = kx1;
				ky2 = ky1 - 1;
			}
			else if (ky2 > ky1)
			{
				ky2 = ky1;
				kx2 = kx1 - 1;
			}
			else
			{
				ky2 = ky1;
				kx2 = kx1 + 1;
			}
		}
		//	下が押されたとき、ぷよのｙ座標を＋１し、落下フラグをセットする
		//	推した瞬間はすぐに落下、押し続けているならキーリピート時間10ミリ秒をすぎたときだけ落下
		else if (PushHitKey(KEY_INPUT_DOWN) ||
			CheckHitKey(KEY_INPUT_DOWN) && nowTime - rpt > 10)
		{
			ky1++; ky2++; 
			flag = true;
			rpt = nowTime;
		}
		//	左右キーを推したときも同じくぷよの座標を左右に動かす
		else if (PushHitKey(KEY_INPUT_LEFT) ||
			CheckHitKey(KEY_INPUT_LEFT) && nowTime - rpt > 150)
		{
			kx1--; kx2--;
			rpt = nowTime;
		}
		else if (PushHitKey(KEY_INPUT_RIGHT) ||
			CheckHitKey(KEY_INPUT_RIGHT) && nowTime - rpt > 150)
		{
			kx1++; kx2++;
			rpt = nowTime;
		}
		//	どのキーも押されていないとき嬌声落下時間をすぎていればぷよのｙ座標を＋１して落下フラグをセット
		else if (nowTime - downCount > downTime)
		{
			ky1++; ky2++;
			flag = true;
			downCount = nowTime;
		}
		//	もしぷよを動かした先ならば、実際の座標に仮の座標を入れます
		else if (flag)
		{
			field[py1][px1] = pNo1;
			field[py2][px2] = pNo2;
			status = FALL;
		}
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