#include "PuyoSystem.h"
#include<DxLib.h>
#include"main.h"

/// <summary>
/// 初期化処理
/// </summary>
void PuyoSystem::Initialize(bool cpu,int offsetX)
{
	puyo = LoadGraph("image/puyo.png");	//	画像を読み込み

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

	isCPU = cpu;
	drawX = offsetX;
}

/// <summary>
///	更新処理
/// </summary>
void PuyoSystem::Update()
{
	nowTime = GetNowCount();

	int kx1 = 0, ky1 = 0;
	int kx2 = 0, ky2 = 0;
	bool keyL = false, keyR = false;
	bool keyU = false, keyD = false;
	bool keyE = false, keyQ = false;
	bool flag = false;
	if (!overFlag)	//	ゲームオーバーでないときに処理を実行
	{
		switch (status)
		{
		case NEXT:	//	ネクストぷよ出現
			px1 = 3; py1 = 1; px2 = 3; py2 = 0;	//	動かすぷよを初期位置にする
			pNo1 = pNext1; pNo2 = pNext2;		//	ネクストぷよから動かすぷよの種類を引継ぎ
			pNext1 = rand() % 5; pNext2 = rand() % 5;	//	ネクストぷよの再設定
			rensa = 0;	//	連鎖をリセット
			status = NORMAL;
			if (isCPU)
			{
				DecideCPU();
			}
			break;

		case NORMAL:	//	通常
			//	仮の座標にぷよの座標を入れておく
			kx1 = px1;
			ky1 = py1;
			kx2 = px2;
			ky2 = py2;

			if (!isCPU)
			{
				
				//	移動用キーと回転用キーが押されているかどうかを調べる
				keyL = CheckHitKey(KEY_INPUT_LEFT);
				keyR = CheckHitKey(KEY_INPUT_RIGHT);
				keyU = CheckHitKey(KEY_INPUT_UP);
				keyD = CheckHitKey(KEY_INPUT_DOWN);

				keyE = PushHitKey(KEY_INPUT_E);
				keyQ = PushHitKey(KEY_INPUT_Q);
			}
			else
			{
				cpuTime = nowTime;
			}
			

			//	カーソルの下を押したとき、時間による強制落下などでぷよが落下中ならtrueになるフラグ
			flag = false;

			if (keyE)	//	Eキーで右回転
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

				if (field[ky2][kx2] == 5)	//	壁際で回転した際、周りに何もなかったら壁を押して回転する
				{
					if (field[ky1][kx1 - 1] == -1)
					{
						kx2 = kx1;
						kx1 = kx1 - 1;
					}
					else if (field[ky1][kx1 + 1] == -1)
					{
						kx2 = kx1;
						kx1 = kx1 + 1;
					}
				}
			}
			else if (keyQ)	//	Qキーで左回転
			{
				if (kx2 > kx1)
				{
					kx2 = kx1;
					ky2 = ky1 - 1;
				}
				else if (kx2 < kx1)
				{
					kx2 = kx1;
					ky2 = ky1 + 1;
				}
				else if (ky2 > ky1)
				{
					ky2 = ky1;
					kx2 = kx1 + 1;
				}
				else
				{
					ky2 = ky1;
					kx2 = kx1 - 1;
				}
				if (field[ky2][kx2] == 5)
				{
					if (field[ky1][kx1 - 1] == -1)
					{
						kx2 = kx1;
						kx1 = kx1 - 1;
					}
					else if (field[ky1][kx1 + 1] == -1)
					{
						kx2 = kx1;
						kx1 = kx1 + 1;
					}
				}
			}
			//	下が押されたとき、ぷよのｙ座標を＋１し、落下フラグをセットする
			//	押した瞬間はすぐに落下、押し続けているならキーリピート時間10ミリ秒をすぎたときだけ落下
			else if (PushHitKey(KEY_INPUT_DOWN) ||
				keyD && nowTime - rpt > 50)
			{
				ky1++; ky2++;
				flag = true;
				rpt = nowTime;
			}
			//	左右キーを推したときも同じくぷよの座標を左右に動かす
			else if (PushHitKey(KEY_INPUT_LEFT) ||
				keyL && nowTime - rpt > 150)
			{
				kx1--; kx2--;
				rpt = nowTime;
			}
			else if (PushHitKey(KEY_INPUT_RIGHT) ||
				keyR && nowTime - rpt > 150)
			{
				kx1++; kx2++;
				rpt = nowTime;
			}
			//	どのキーも押されていないとき強制落下時間をすぎていればぷよのｙ座標を＋１して落下フラグをセット
			else if (nowTime - downCount > downTime)
			{
				ky1++; ky2++;
				flag = true;
				downCount = nowTime;
			}

			//	もしぷよを動かした先ならば、実際の座標に仮の座標を入れます
			if (field[ky1][kx1] == -1 &&
				field[ky2][kx2] == -1)
			{
				px1 = kx1; py1 = ky1;
				px2 = kx2; py2 = ky2;
			}
			//	もしぷよを動かした先が空ではなく壁か他のぷよに当たったとかつ落下中のとき
			else if (flag)
			{
				//	現在のぷ夜を画面配列に入れる
				field[py1][px1] = pNo1;
				field[py2][px2] = pNo2;
				//	状態変数を落下中にする
				status = FALL;
			}
			break;

		case FALL:	//	ぷよ落下
			Sleep(50);	//	５０f待機
			flag = false;

			//	ぷよが一つでも落下中であればフラグが正になる
			//	画面の一番下から上へ順次調べてる
			for (int y = 12; y >= 0; y--)
			{
				for (int x = 1; x < 7; x++)
				{
					//	現在調べている座標にぷよがあるかつその一つ下が空間ならば
					if (field[y][x] != -1 && field[y + 1][x] == -1)
					{
						//	落下処理を行う
						field[y + 1][x] = field[y][x];
						field[y][x] = -1;
						flag = true;
					}
				}
			}

			//	ぷよが一つも落下中でなければ状態をぷよ消しチェックにする
			if (flag == false)
			{
				status = ERASE1;
			}
			break;

		case ERASE1:	//ぷよ消去前
			flag = false;	//	一つでも連結ぷよがあればこのフラグがtrueになる

			//	結合チェック配列と結合リストを全てクリア
			for (int y = 0; y < 15; y++)
			{
				for (int x = 0; x < 8; x++)
				{
					cmb[y][x] = 0;
				}
			}
			for (int i = 0; i < 30; i++)
			{
				eraceList[i] = false;
			}

			//	画面の一番下から上、左から右に順次結合チェック
			for (int y = 13, i = 0; y >= 0; y--)
			{
				for (int x = 1; x < 7; ++x)
				{
					//	まだ結合チェックを行っていなくてなおかつそこが空間でなければ
					if (cmb[y][x] == 0 &&
						field[y][x] != -1 &&
						field[y][x] != 5)
					{
						i++;

						//	現在の座標にあるぷよから繋がっているぷよの数を変数retに代入
						int ret = CheckCombine(x, y, field[y][x], i);

						//	繋がってるぷよの数が４以上ならば
						if (ret >= 4)
						{
							flag = true;			//	連結フラグをセット
							eraceList[i] = true;	//	結合リストをセット
							score += ret * 10;		//	得点を繋がった数＊１０
						}
					}
				}
			}

			if (flag)		//	結合ぷよが存在する場合
			{
				for (int y = 13; y >= 0; y--)
				{
					for (int x = 1; x < 7; x++)
					{
						if (eraceList[cmb[y][x]])
						{
							field[y][x] = 5;	//	結合ぷ夜を灰色の消しぷよに入れ替え
						}
					}
				}
				rensa++;	//	連鎖を1増やす
				status = ERASE2;
			}
			else			//	結合ぷよが存在しない場合
			{
				for (int y = 1; y >= 0; y--)
				{
					for (int x = 1; x < 7; x++)
					{
						if (field[y][x] != -1)	//	上部２段のどこかにぷよが存在するかを調べる
						{
							overFlag = true;	//	あればゲームオーバーフラグをセット
						}
					}
				}
				status = NEXT;
			}
			break;

		case ERASE2:	//	ぷよ消去中
			Sleep(500);	//	５００ｆ待機
			for (int y = 13; y >= 0; y--)
			{
				for (int x = 1; x < 7; x++)
				{
					if (field[y][x] == 5)
					{
						field[y][x] = -1;
					}
				}
			}
			status = FALL;
		}
	}

	//	描画処理
	Draw();
}

/// <summary>
/// 描画処理
/// </summary>
void PuyoSystem::Draw()
{
	DrawBox(192, 0, 256, 448, GetColor(150, 150, 150), false);	//	画面右側灰色の四角
	DrawLine(0, 64, 192, 64, GetColor(255, 255, 255));		//	ゲームオーバーになる線

	//	画面配列を見てぷよを描く
	for (int y = 0; y < 14; y++)
	{
		for (int x = 1; x < 7; x++)
		{
			if (field[y][x] != -1)
			{
				DrawRectGraph((x - 1) * 32, y * 32, field[y][x] * 32, 0, 32, 32, puyo, TRUE);
			}
		}
	}

	if (status == NORMAL)
	{
		//	現在のぷよを表示
		DrawRectGraph((px1 - 1) * 32, py1 * 32, pNo1 * 32, 0, 32, 32, puyo, TRUE);
		DrawRectGraph((px2 - 1) * 32, py2 * 32, pNo2 * 32, 0, 32, 32, puyo, TRUE);

		//	ネクストぷよを表示
		DrawRectGraph(208, 144, pNext2 * 32, 0, 32, 32, puyo, TRUE);
		DrawRectGraph(208, 144 + 32, pNext1 * 32, 0, 32, 32, puyo, TRUE);
	}

	if (rensa != 0)
	{
		DrawFormatString(50, 250, GetColor(255, 255, 255), "%dれんさ！", rensa);
	}

	//	スコアの表示
	DrawFormatString(20, 500, GetColor(255, 255, 255), "score:%d", score);

	if (overFlag)	//	ゲームオーバーになったらゲームオーバーテキストを表示
	{
		DrawString(50, 250, "GameOver...", GetColor(255, 255, 255));
	}
}

/// <summary>
/// 終了処理
/// </summary>
void PuyoSystem::Exit()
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
int PuyoSystem::CheckCombine(int x, int y, int pno, int cno)
{
	if (x < 1 || x > 6 || y < 0 || y > 13)
		return 0;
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

bool PuyoSystem::CheckGameOver()
{
	if (overFlag)
	{
		return true;
	}
	return false;
}


void PuyoSystem::DecideCPU()
{
	const int dx[4] = { 0,1,0,-1 };
	const int dy[4] = { -1,0,1,0 };
	int bestscore = -100000;

	for (int rot = 0; rot < 4; rot++)
	{
		for (int x = 1; x < 7; x++)
		{
			int x2 = x + dx[rot];
			if (x2 < 1 || x2>6)
			{
				continue;
			}
			int copy[15][8];
			memcpy(copy, field, sizeof(copy));

			int y1, y2;
			if (rot == 2)
			{
				y2 = DropY(copy, x2); if (y2 < 0)	continue;
				copy[y2][x2] = pNo2;
				y1 = DropY(copy, x); if (y1 < 0)	continue;
				copy[y1][x] = pNo1;
			}
			else
			{
				y1 = DropY(copy, x); if (y1 < 0)	continue;
				copy[y1][x] = pNo1;
				y2 = DropY(copy, x2); if (y2 < 0)	continue;
				copy[y2][x2] = pNo2;
			}

			int c1 = CountConnect(copy, x, y1, pNo1);
			int c2 = CountConnect(copy, x2, y2, pNo2);
			int score = c1 * c1 + c2 * c2;
			if (c1 >= 4)	score += 1000;
			if (c2 >= 4)	score += 1000;
			score -= HeightPenalty(copy);

			if (score > bestscore)
			{
				bestscore = score;
				cpuTargetX = x;
				cpuTargetY = rot;	//	回転目標
			}
		}
	}
}