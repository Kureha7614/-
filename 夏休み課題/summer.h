#pragma once

const int MIN = 1;
const int MAX = 6;
const int MAX_MASU = 9;

void DiceRoll(int& dice1, int& dice2);
bool CanTake(int number, const bool map[]);
bool IsFull(const bool map[]);
void ShowMap(const bool map[]);
bool PlayerTurn(bool map[]);
bool CpuTurn(bool map[]);
void Game();
