#include <iostream>
#include <cstdlib>
#include <ctime>
#include "summer.h"

using namespace std;
// ダイスを振る関数
void DiceRoll(int& dice1, int& dice2)
{
	dice1 = rand() % MAX + MIN;
	dice2 = rand() % MAX + MIN;
}
// 指定されたマスが取れるかどうかを判定する関数
bool CanTake(int number, const bool map[])
{
	if (number < 1 || number > MAX_MASU)
	{
		return false;
	}
	return map[number - 1] == false;
}
// マップがすべて埋まっているかどうかを判定する関数
bool IsFull(const bool map[])
{
	for (int i = 0; i < MAX_MASU; i++)
	{
		if (map[i] == false)
		{
			return false;
		}
	}
	return true;
}
// マップを表示する関数
void ShowMap(const bool map[])
{
	cout << "現在のマップ" << endl;
	for (int i = 0; i < MAX_MASU; i++)
	{
		if (map[i])
		{
			cout << "[×]";
		}
		else
		{
			cout << "[" << i + 1 << "]";
		}
	}
	cout << endl;
}
// プレイヤーのターンを処理する関数
bool PlayerTurn(bool map[])
{
	int dice1;
	int dice2;
	int choice;
	int selected;

	cout << "あなたのターンです。" << endl;
	DiceRoll(dice1, dice2);
	cout << "ダイス1: " << dice1 << endl;
	cout << "ダイス2: " << dice2 << endl;
	cout << "合計: " << dice1 + dice2 << endl;
	// 取れるマスがない場合はターンを終了する
	if (!CanTake(dice1, map) && !CanTake(dice2, map) &&
		!CanTake(dice1 + dice2, map))
	{
		cout << "取れるマスがありません。" << endl;
		return false;
	}
	// プレイヤーに取るマスを選ばせる
	while (true)
	{
		cout << "取るマスを選んでください。" << endl;
		cout << "0. 合計" << endl;
		cout << "1. ダイス1" << endl;
		cout << "2. ダイス2" << endl;
		cin >> choice;

		if (cin.fail())
		{
			cin.clear();
			// 入力バッファをクリアする
			cin.ignore(10000, '\n');
			cout << "0～2の数字を入力してください。" << endl;
			continue;
		}
		// 選択に応じてマスを決定する
		switch (choice)
		{
		case 0:
			selected = dice1 + dice2;
			break;
		case 1:
			selected = dice1;
			break;
		case 2:
			selected = dice2;
			break;
		default:
			cout << "0～2の数字を入力してください。" << endl;
			continue;
		}

		if (!CanTake(selected, map))
		{
			cout << "そのマスは範囲外、またはすでに取られています。" << endl;
			continue;
		}

		map[selected - 1] = true;
		cout << "プレイヤーは" << selected << "番のマスを取りました。" << endl;
		return true;
	}
}
// CPUのターンを処理する関数
bool CpuTurn(bool map[])
{
	//変数
	int dice1;
	int dice2;
	int selected;
	//CPUのターン
	cout << "CPUのターンです。" << endl;
	DiceRoll(dice1, dice2);
	cout << "ダイス1: " << dice1 << endl;
	cout << "ダイス2: " << dice2 << endl;
	cout << "合計: " << dice1 + dice2 << endl;
	//CPUは取れるマスがあれば、合計を優先して取る
	if (CanTake(dice1 + dice2, map))
	{
		selected = dice1 + dice2;
	}
	else if (CanTake(dice1, map))
	{
		selected = dice1;
	}
	else if (CanTake(dice2, map))
	{
		selected = dice2;
	}
	else
	{
		cout << "CPUは取れるマスがありません。" << endl;
		return false;
	}

	map[selected - 1] = true;
	cout << "CPUは" << selected << "番のマスを取りました。" << endl;
	return true;
}

void Game()
{
	bool map[MAX_MASU] = {};
	// 乱数の初期化
	srand(unsigned(time(NULL)));

	cout << "ゲームスタート！" << endl;
	ShowMap(map);

	while (true)
	{
		// プレイヤーのターンにならなかったら
		if (!PlayerTurn(map))
		{
			cout << "CPUの勝ちです！" << endl;
			break;
		}
		ShowMap(map);
		//マップがすべて埋まっていたら
		if (IsFull(map))
		{
			cout << "プレイヤーの勝ちです！" << endl;
			break;
		}
		// CPUのターンにならなかったら
		if (!CpuTurn(map))
		{
			cout << "プレイヤーの勝ちです！" << endl;
			break;
		}
		ShowMap(map);
		//マップがすべて埋まっていたら
		if (IsFull(map))
		{
			cout << "CPUの勝ちです！" << endl;
			break;
		}
	}
}
