#pragma once

/// <summary>サイコロ最小</summary>
const int MIN = 1;

/// <summary>サイコロ最大</summary>
const int MAX = 6;

/// <summary>ゲームで使用するマスの総数。</summary>
const int MAX_MASU = 9;

/// <summary>2個の六面サイコロを振る</summary>
void DiceRoll(int& dice1, int& dice2);

/// <summary>指定された番号のマスを取得できるか確認</summary>
bool CanTake(int number, const bool map[]);

/// <summary>すべてのマスが取得済みか確認</summary>
bool IsFull(const bool map[]);

/// <summary>現在のマスの状態を画面に表示</summary>
void ShowMap(const bool map[]);

/// <summary>プレイヤーのターンを実行</summary>
bool PlayerTurn(bool map[]);

/// <summary>CPUのターンを実行</summary>
bool CpuTurn(bool map[]);

/// <summary>ゲーム</summary>
void Game();
