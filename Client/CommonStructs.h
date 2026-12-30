#pragma once

struct AttackInfo {
	GameObjectHandle attakee;
	int damage;
};

struct PlayerStatus {
	int level = 1;
	int currency = 0;
};
