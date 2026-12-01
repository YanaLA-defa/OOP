#pragma once

// Набор начальных характеристик робота. Корректность значений проверяет конструктор Robot.
struct RobotStats {
	int health;
	int max_health;
	int attack;
	int energy;
	int max_energy;
	int exp;
	int exp_to_level;
	int speed;
	int sight_range;
};
