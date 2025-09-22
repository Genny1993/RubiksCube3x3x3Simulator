#pragma once
#include <string>
#include <map>

enum COLOR {
	WHITE,
	BLUE,
	RED,
	GREEN,
	ORANGE,
	YELLOW,
	ANY
};

std::map<COLOR, std::string> colorMap = {
	{WHITE, "\033[97m[|]\033[0m"},
	{BLUE, "\033[94m[|]\033[0m"},
	{RED, "\033[91m[|]\033[0m"},
	{GREEN, "\033[92m[|]\033[0m"},
	{ORANGE, "\033[38;5;208m[|]\033[0m"},
	{YELLOW, "\033[93m[|]\033[0m"},
	{ANY, "\033[38;5;54m[|]\033[0m"}
};

void enableANSI() {
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	if (hOut == INVALID_HANDLE_VALUE) return;
	DWORD dwMode = 0;
	if (!GetConsoleMode(hOut, &dwMode)) return;
	dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
	SetConsoleMode(hOut, dwMode);
}

class Cube3x3 {
public:
	COLOR cube[6][3][3];
	//Инициализация
	Cube3x3();
	void startPosition();
	void clone(Cube3x3 x);
	//Распечатка
	std::string getPosString() const;
	void printPos() const;
	//Вращения
	bool isLegalMove(std::string move);
	bool executeMove(std::string move);

private:
	void rotate_F();
	void rotate_Fb();
	void rotate_F2();
	void rotate_Fb2();

	void rotate_R();
	void rotate_Rb();
	void rotate_R2();
	void rotate_Rb2();

	void rotate_L();
	void rotate_Lb();
	void rotate_L2();
	void rotate_Lb2();

	void rotate_U();
	void rotate_Ub();
	void rotate_U2();
	void rotate_Ub2();

	void rotate_D();
	void rotate_Db();
	void rotate_D2();
	void rotate_Db2();

	void rotate_B();
	void rotate_Bb();
	void rotate_B2();
	void rotate_Bb2();

	void rotate_M();
	void rotate_Mb();
	void rotate_M2();
	void rotate_Mb2();

	void rotate_E();
	void rotate_Eb();
	void rotate_E2();
	void rotate_Eb2();

	void rotate_S();
	void rotate_Sb();
	void rotate_S2();
	void rotate_Sb2();

	void rotate_X();
	void rotate_Xb();
	void rotate_X2();
	void rotate_Xb2();

	void rotate_Y();
	void rotate_Yb();
	void rotate_Y2();
	void rotate_Yb2();

	void rotate_Z();
	void rotate_Zb();
	void rotate_Z2();
	void rotate_Zb2();
};

Cube3x3::Cube3x3() {
	this->startPosition();
}

void Cube3x3::startPosition() {
	enableANSI();
	//Белая сторона
	this->cube[0][0][0] = COLOR::WHITE;
	this->cube[0][0][1] = COLOR::WHITE;
	this->cube[0][0][2] = COLOR::WHITE;
	this->cube[0][1][0] = COLOR::WHITE;
	this->cube[0][1][1] = COLOR::WHITE;
	this->cube[0][1][2] = COLOR::WHITE;
	this->cube[0][2][0] = COLOR::WHITE;
	this->cube[0][2][1] = COLOR::WHITE;
	this->cube[0][2][2] = COLOR::WHITE;

	//Красная сторона
	this->cube[1][0][0] = COLOR::RED;
	this->cube[1][0][1] = COLOR::RED;
	this->cube[1][0][2] = COLOR::RED;
	this->cube[1][1][0] = COLOR::RED;
	this->cube[1][1][1] = COLOR::RED;
	this->cube[1][1][2] = COLOR::RED;
	this->cube[1][2][0] = COLOR::RED;
	this->cube[1][2][1] = COLOR::RED;
	this->cube[1][2][2] = COLOR::RED;

	//Синяя сторона
	this->cube[2][0][0] = COLOR::BLUE;
	this->cube[2][0][1] = COLOR::BLUE;
	this->cube[2][0][2] = COLOR::BLUE;
	this->cube[2][1][0] = COLOR::BLUE;
	this->cube[2][1][1] = COLOR::BLUE;
	this->cube[2][1][2] = COLOR::BLUE;
	this->cube[2][2][0] = COLOR::BLUE;
	this->cube[2][2][1] = COLOR::BLUE;
	this->cube[2][2][2] = COLOR::BLUE;

	//Оранжевая сторона
	this->cube[3][0][0] = COLOR::ORANGE;
	this->cube[3][0][1] = COLOR::ORANGE;
	this->cube[3][0][2] = COLOR::ORANGE;
	this->cube[3][1][0] = COLOR::ORANGE;
	this->cube[3][1][1] = COLOR::ORANGE;
	this->cube[3][1][2] = COLOR::ORANGE;
	this->cube[3][2][0] = COLOR::ORANGE;
	this->cube[3][2][1] = COLOR::ORANGE;
	this->cube[3][2][2] = COLOR::ORANGE;

	//Желтая сторона
	this->cube[4][0][0] = COLOR::YELLOW;
	this->cube[4][0][1] = COLOR::YELLOW;
	this->cube[4][0][2] = COLOR::YELLOW;
	this->cube[4][1][0] = COLOR::YELLOW;
	this->cube[4][1][1] = COLOR::YELLOW;
	this->cube[4][1][2] = COLOR::YELLOW;
	this->cube[4][2][0] = COLOR::YELLOW;
	this->cube[4][2][1] = COLOR::YELLOW;
	this->cube[4][2][2] = COLOR::YELLOW;

	//Зеленая сторона
	this->cube[5][0][0] = COLOR::GREEN;
	this->cube[5][0][1] = COLOR::GREEN;
	this->cube[5][0][2] = COLOR::GREEN;
	this->cube[5][1][0] = COLOR::GREEN;
	this->cube[5][1][1] = COLOR::GREEN;
	this->cube[5][1][2] = COLOR::GREEN;
	this->cube[5][2][0] = COLOR::GREEN;
	this->cube[5][2][1] = COLOR::GREEN;
	this->cube[5][2][2] = COLOR::GREEN;
}

void Cube3x3::clone(Cube3x3 x) {
	for (int i = 0; i < 6; ++i) {
		for (int j = 0; j < 3; ++j) {
			for (int k = 0; k < 3; ++k) {
				this->cube[i][j][k] = x.cube[i][j][k];
			}
		}
	}
}

std::string Cube3x3::getPosString() const {

	std::string result = "|-------------------------------|\n";
	result += "|       CURRENT POSITION:       |\n";
	result += "|-------------------------------|\n";
	for (int i = 0; i < 3; ++i) {
		result += "|           ";
		for (int j = 0; j < 3; ++j) {
			result += colorMap[this->cube[0][i][j]];
		}
		result += "           |\n";
	}
	result += "|                               |\n";

	for (int i = 0; i < 3; ++i) {
		result += "| ";
		for (int j = 1; j < 4; ++j) {
			for (int k = 0; k < 3; ++k) {
				result += colorMap[this->cube[j][i][k]];
			}
			result += " ";
		}
		result += "|\n";
	}
	result += "|                               |\n";

	for (int i = 0; i < 3; ++i) {
		result += "|           ";
		for (int j = 0; j < 3; ++j) {
			result += colorMap[this->cube[4][i][j]];
		}
		result += "           |\n";
	}
	result += "|                               |\n";

	for (int i = 0; i < 3; ++i) {
		result += "|           ";
		for (int j = 0; j < 3; ++j) {
			result += colorMap[this->cube[5][i][j]];
		}
		result += "           |\n";
	}
	result += "|                               |\n";
	result += "|-------------------------------|\n";
	return result;
}

void Cube3x3::printPos() const {
	std::cout << this->getPosString() << std::endl;
}

bool Cube3x3::isLegalMove(std::string move) {
	if (move == "L" || move == "l" ||
		move == "L\'" || move == "l\'" ||
		move == "L2" || move == "l2" ||
		move == "L\'2" || move == "l\'2" ||
		move == "R" || move == "r" ||
		move == "R\'" || move == "r\'" ||
		move == "R2" || move == "r2" ||
		move == "R\'2" || move == "r\'2" ||
		move == "F" || move == "f" ||
		move == "F\'" || move == "f\'" ||
		move == "F2" || move == "f2" ||
		move == "F\'2" || move == "f\'2" ||
		move == "B" || move == "b" ||
		move == "B\'" || move == "b\'" ||
		move == "B2" || move == "b2" ||
		move == "B\'2" || move == "b\'2" ||
		move == "U" || move == "u" ||
		move == "U\'" || move == "u\'" ||
		move == "U2" || move == "u2" ||
		move == "U\'2" || move == "u\'2" ||
		move == "D" || move == "d" ||
		move == "D\'" || move == "d\'" ||
		move == "D2" || move == "d2" ||
		move == "D\'2" || move == "d\'2" ||
		move == "M" || move == "m" ||
		move == "M\'" || move == "m\'" ||
		move == "M2" || move == "m2" ||
		move == "M\'2" || move == "m\'2" ||
		move == "E" || move == "e" ||
		move == "E\'" || move == "e\'" ||
		move == "E2" || move == "e2" ||
		move == "E\'2" || move == "e\'2" ||
		move == "S" || move == "s" ||
		move == "S\'" || move == "s\'" ||
		move == "S2" || move == "s2" ||
		move == "S\'2" || move == "s\'2" ||
		move == "X" || move == "x" ||
		move == "X\'" || move == "x\'" ||
		move == "X2" || move == "x2" ||
		move == "X\'2" || move == "x\'2" ||
		move == "Y" || move == "y" ||
		move == "Y\'" || move == "y\'" ||
		move == "Y2" || move == "y2" ||
		move == "Y\'2" || move == "y\'2" ||
		move == "Z" || move == "z" ||
		move == "Z\'" || move == "z\'" ||
		move == "Z2" || move == "z2" ||
		move == "Z\'2" || move == "z\'2") {
		return true;
	}
	return false;
}

bool Cube3x3::executeMove(std::string move) {
	if (!this->isLegalMove(move)) {
		return false;
	}

	if (move == "L" || move == "l") {
		this->rotate_L();
	}
	if (move == "L\'" || move == "l\'") {
		this->rotate_Lb();
	}

	if (move == "L2" || move == "l2") {
		this->rotate_L2();
	}

	if (move == "L\'2" || move == "l\'2") {
		this->rotate_Lb2();
	}

	if (move == "R" || move == "r") {
		this->rotate_R();
	}
	if (move == "R\'" || move == "r\'") {
		this->rotate_Rb();
	}

	if (move == "R2" || move == "r2") {
		this->rotate_R2();
	}

	if (move == "R\'2" || move == "r\'2") {
		this->rotate_Rb2();
	}

	if (move == "F" || move == "f") {
		this->rotate_F();
	}
	if (move == "F\'" || move == "f\'") {
		this->rotate_Fb();
	}

	if (move == "F2" || move == "f2") {
		this->rotate_F2();
	}

	if (move == "F\'2" || move == "f\'2") {
		this->rotate_Fb2();
	}

	if (move == "B" || move == "b") {
		this->rotate_B();
	}
	if (move == "B\'" || move == "b\'") {
		this->rotate_Bb();
	}

	if (move == "B2" || move == "b2") {
		this->rotate_B2();
	}

	if (move == "B\'2" || move == "b\'2") {
		this->rotate_Bb2();
	}

	if (move == "U" || move == "u") {
		this->rotate_U();
	}
	if (move == "U\'" || move == "u\'") {
		this->rotate_Ub();
	}

	if (move == "U2" || move == "u2") {
		this->rotate_U2();
	}

	if (move == "U\'2" || move == "u\'2") {
		this->rotate_Ub2();
	}

	if (move == "D" || move == "d") {
		this->rotate_D();
	}
	if (move == "D\'" || move == "d\'") {
		this->rotate_Db();
	}

	if (move == "D2" || move == "d2") {
		this->rotate_D2();
	}

	if (move == "D\'2" || move == "d\'2") {
		this->rotate_Db2();
	}

	if (move == "M" || move == "m") {
		this->rotate_M();
	}

	if (move == "M\'" || move == "m\'") {
		this->rotate_Mb();
	}

	if (move == "M2" || move == "m2") {
		this->rotate_M2();
	}

	if (move == "M\'2" || move == "m\'2") {
		this->rotate_Mb2();
	}

	if (move == "E" || move == "e") {
		this->rotate_E();
	}

	if (move == "E\'" || move == "e\'") {
		this->rotate_Eb();
	}

	if (move == "E2" || move == "e2") {
		this->rotate_E2();
	}

	if (move == "E\'2" || move == "e\'2") {
		this->rotate_Eb2();
	}

	if (move == "S" || move == "s") {
		this->rotate_S();
	}

	if (move == "S\'" || move == "s\'") {
		this->rotate_Sb();
	}

	if (move == "S2" || move == "s2") {
		this->rotate_S2();
	}

	if (move == "S\'2" || move == "S\'2") {
		this->rotate_Sb2();
	}

	if (move == "X" || move == "x") {
		this->rotate_X();
	}

	if (move == "X\'" || move == "x\'") {
		this->rotate_Xb();
	}

	if (move == "X2" || move == "x2") {
		this->rotate_X2();
	}

	if (move == "X\'2" || move == "x\'2") {
		this->rotate_Xb2();
	}

	if (move == "Y" || move == "y") {
		this->rotate_Y();
	}

	if (move == "Y\'" || move == "y\'") {
		this->rotate_Yb();
	}

	if (move == "Y2" || move == "y2") {
		this->rotate_Y2();
	}

	if (move == "Y\'2" || move == "y\'2") {
		this->rotate_Yb2();
	}

	if (move == "Z" || move == "z") {
		this->rotate_Z();
	}

	if (move == "Z\'" || move == "z\'") {
		this->rotate_Zb();
	}

	if (move == "Z2" || move == "z2") {
		this->rotate_Z2();
	}

	if (move == "Z\'2" || move == "z\'2") {
		this->rotate_Zb2();
	}

	return true;
}

void Cube3x3::rotate_F() {
	Cube3x3 new_cube;
	new_cube.clone(*this);

	new_cube.cube[2][0][2] = this->cube[2][0][0];
	new_cube.cube[2][1][2] = this->cube[2][0][1];
	new_cube.cube[2][2][2] = this->cube[2][0][2];
	new_cube.cube[2][2][1] = this->cube[2][1][2];
	new_cube.cube[2][2][0] = this->cube[2][2][2];
	new_cube.cube[2][1][0] = this->cube[2][2][1];
	new_cube.cube[2][0][0] = this->cube[2][2][0];
	new_cube.cube[2][0][1] = this->cube[2][1][0];

	new_cube.cube[3][0][0] = this->cube[0][2][0];
	new_cube.cube[3][1][0] = this->cube[0][2][1];
	new_cube.cube[3][2][0] = this->cube[0][2][2];

	new_cube.cube[4][0][2] = this->cube[3][0][0];
	new_cube.cube[4][0][1] = this->cube[3][1][0];
	new_cube.cube[4][0][0] = this->cube[3][2][0];

	new_cube.cube[1][0][2] = this->cube[4][0][0];
	new_cube.cube[1][1][2] = this->cube[4][0][1];
	new_cube.cube[1][2][2] = this->cube[4][0][2];

	new_cube.cube[0][2][2] = this->cube[1][0][2];
	new_cube.cube[0][2][1] = this->cube[1][1][2];
	new_cube.cube[0][2][0] = this->cube[1][2][2];

	this->clone(new_cube);
}

void Cube3x3::rotate_Fb() {
	Cube3x3 new_cube;
	new_cube.clone(*this);

	new_cube.cube[2][0][0] = this->cube[2][0][2];
	new_cube.cube[2][0][1] = this->cube[2][1][2];
	new_cube.cube[2][0][2] = this->cube[2][2][2];
	new_cube.cube[2][1][2] = this->cube[2][2][1];
	new_cube.cube[2][2][2] = this->cube[2][2][0];
	new_cube.cube[2][2][1] = this->cube[2][1][0];
	new_cube.cube[2][2][0] = this->cube[2][0][0];
	new_cube.cube[2][1][0] = this->cube[2][0][1];

	new_cube.cube[0][2][0] = this->cube[3][0][0];
	new_cube.cube[0][2][1] = this->cube[3][1][0];
	new_cube.cube[0][2][2] = this->cube[3][2][0];

	new_cube.cube[3][0][0] = this->cube[4][0][2];
	new_cube.cube[3][1][0] = this->cube[4][0][1];
	new_cube.cube[3][2][0] = this->cube[4][0][0];

	new_cube.cube[4][0][0] = this->cube[1][0][2];
	new_cube.cube[4][0][1] = this->cube[1][1][2];
	new_cube.cube[4][0][2] = this->cube[1][2][2];

	new_cube.cube[1][0][2] = this->cube[0][2][2];
	new_cube.cube[1][1][2] = this->cube[0][2][1];
	new_cube.cube[1][2][2] = this->cube[0][2][0];

	this->clone(new_cube);
}

void Cube3x3::rotate_F2() {
	this->rotate_F();
	this->rotate_F();
}

void Cube3x3::rotate_Fb2() {
	this->rotate_F2();
}

void Cube3x3::rotate_R() {
	Cube3x3 new_cube;
	new_cube.clone(*this);

	new_cube.cube[3][0][2] = this->cube[3][0][0];
	new_cube.cube[3][1][2] = this->cube[3][0][1];
	new_cube.cube[3][2][2] = this->cube[3][0][2];
	new_cube.cube[3][2][1] = this->cube[3][1][2];
	new_cube.cube[3][2][0] = this->cube[3][2][2];
	new_cube.cube[3][1][0] = this->cube[3][2][1];
	new_cube.cube[3][0][0] = this->cube[3][2][0];
	new_cube.cube[3][0][1] = this->cube[3][1][0];

	new_cube.cube[0][0][2] = this->cube[2][0][2];
	new_cube.cube[0][1][2] = this->cube[2][1][2];
	new_cube.cube[0][2][2] = this->cube[2][2][2];

	new_cube.cube[5][0][2] = this->cube[0][0][2];
	new_cube.cube[5][1][2] = this->cube[0][1][2];
	new_cube.cube[5][2][2] = this->cube[0][2][2];

	new_cube.cube[4][0][2] = this->cube[5][0][2];
	new_cube.cube[4][1][2] = this->cube[5][1][2];
	new_cube.cube[4][2][2] = this->cube[5][2][2];

	new_cube.cube[2][0][2] = this->cube[4][0][2];
	new_cube.cube[2][1][2] = this->cube[4][1][2];
	new_cube.cube[2][2][2] = this->cube[4][2][2];

	this->clone(new_cube);
}

void Cube3x3::rotate_Rb() {
	Cube3x3 new_cube;
	new_cube.clone(*this);

	new_cube.cube[3][0][0] = this->cube[3][0][2];
	new_cube.cube[3][0][1] = this->cube[3][1][2];
	new_cube.cube[3][0][2] = this->cube[3][2][2];
	new_cube.cube[3][1][2] = this->cube[3][2][1];
	new_cube.cube[3][2][2] = this->cube[3][2][0];
	new_cube.cube[3][2][1] = this->cube[3][1][0];
	new_cube.cube[3][2][0] = this->cube[3][0][0];
	new_cube.cube[3][1][0] = this->cube[3][0][1];

	new_cube.cube[2][0][2] = this->cube[0][0][2];
	new_cube.cube[2][1][2] = this->cube[0][1][2];
	new_cube.cube[2][2][2] = this->cube[0][2][2];

	new_cube.cube[0][0][2] = this->cube[5][0][2];
	new_cube.cube[0][1][2] = this->cube[5][1][2];
	new_cube.cube[0][2][2] = this->cube[5][2][2];

	new_cube.cube[5][0][2] = this->cube[4][0][2];
	new_cube.cube[5][1][2] = this->cube[4][1][2];
	new_cube.cube[5][2][2] = this->cube[4][2][2];

	new_cube.cube[4][0][2] = this->cube[2][0][2];
	new_cube.cube[4][1][2] = this->cube[2][1][2];
	new_cube.cube[4][2][2] = this->cube[2][2][2];

	this->clone(new_cube);
}

void Cube3x3::rotate_R2() {
	this->rotate_R();
	this->rotate_R();
}

void Cube3x3::rotate_Rb2() {
	this->rotate_R2();
}

void Cube3x3::rotate_L() {
	Cube3x3 new_cube;
	new_cube.clone(*this);

	new_cube.cube[1][0][2] = this->cube[1][0][0];
	new_cube.cube[1][1][2] = this->cube[1][0][1];
	new_cube.cube[1][2][2] = this->cube[1][0][2];
	new_cube.cube[1][2][1] = this->cube[1][1][2];
	new_cube.cube[1][2][0] = this->cube[1][2][2];
	new_cube.cube[1][1][0] = this->cube[1][2][1];
	new_cube.cube[1][0][0] = this->cube[1][2][0];
	new_cube.cube[1][0][1] = this->cube[1][1][0];

	new_cube.cube[4][0][0] = this->cube[2][0][0];
	new_cube.cube[4][1][0] = this->cube[2][1][0];
	new_cube.cube[4][2][0] = this->cube[2][2][0];

	new_cube.cube[5][0][0] = this->cube[4][0][0];
	new_cube.cube[5][1][0] = this->cube[4][1][0];
	new_cube.cube[5][2][0] = this->cube[4][2][0];

	new_cube.cube[0][0][0] = this->cube[5][0][0];
	new_cube.cube[0][1][0] = this->cube[5][1][0];
	new_cube.cube[0][2][0] = this->cube[5][2][0];

	new_cube.cube[2][0][0] = this->cube[0][0][0];
	new_cube.cube[2][1][0] = this->cube[0][1][0];
	new_cube.cube[2][2][0] = this->cube[0][2][0];

	this->clone(new_cube);
}

void Cube3x3::rotate_Lb() {
	Cube3x3 new_cube;
	new_cube.clone(*this);

	new_cube.cube[1][0][0] = this->cube[1][0][2];
	new_cube.cube[1][0][1] = this->cube[1][1][2];
	new_cube.cube[1][0][2] = this->cube[1][2][2];
	new_cube.cube[1][1][2] = this->cube[1][2][1];
	new_cube.cube[1][2][2] = this->cube[1][2][0];
	new_cube.cube[1][2][1] = this->cube[1][1][0];
	new_cube.cube[1][2][0] = this->cube[1][0][0];
	new_cube.cube[1][1][0] = this->cube[1][0][1];

	new_cube.cube[2][0][0] = this->cube[4][0][0];
	new_cube.cube[2][1][0] = this->cube[4][1][0];
	new_cube.cube[2][2][0] = this->cube[4][2][0];

	new_cube.cube[4][0][0] = this->cube[5][0][0];
	new_cube.cube[4][1][0] = this->cube[5][1][0];
	new_cube.cube[4][2][0] = this->cube[5][2][0];

	new_cube.cube[5][0][0] = this->cube[0][0][0];
	new_cube.cube[5][1][0] = this->cube[0][1][0];
	new_cube.cube[5][2][0] = this->cube[0][2][0];

	new_cube.cube[0][0][0] = this->cube[2][0][0];
	new_cube.cube[0][1][0] = this->cube[2][1][0];
	new_cube.cube[0][2][0] = this->cube[2][2][0];

	this->clone(new_cube);
}

void Cube3x3::rotate_L2() {
	this->rotate_L();
	this->rotate_L();
}

void Cube3x3::rotate_Lb2() {
	this->rotate_L2();
}

void Cube3x3::rotate_U() {
	Cube3x3 new_cube;
	new_cube.clone(*this);

	new_cube.cube[0][0][2] = this->cube[0][0][0];
	new_cube.cube[0][1][2] = this->cube[0][0][1];
	new_cube.cube[0][2][2] = this->cube[0][0][2];
	new_cube.cube[0][2][1] = this->cube[0][1][2];
	new_cube.cube[0][2][0] = this->cube[0][2][2];
	new_cube.cube[0][1][0] = this->cube[0][2][1];
	new_cube.cube[0][0][0] = this->cube[0][2][0];
	new_cube.cube[0][0][1] = this->cube[0][1][0];

	new_cube.cube[1][0][0] = this->cube[2][0][0];
	new_cube.cube[1][0][1] = this->cube[2][0][1];
	new_cube.cube[1][0][2] = this->cube[2][0][2];

	new_cube.cube[5][2][2] = this->cube[1][0][0];
	new_cube.cube[5][2][1] = this->cube[1][0][1];
	new_cube.cube[5][2][0] = this->cube[1][0][2];

	new_cube.cube[3][0][0] = this->cube[5][2][2];
	new_cube.cube[3][0][1] = this->cube[5][2][1];
	new_cube.cube[3][0][2] = this->cube[5][2][0];

	new_cube.cube[2][0][0] = this->cube[3][0][0];
	new_cube.cube[2][0][1] = this->cube[3][0][1];
	new_cube.cube[2][0][2] = this->cube[3][0][2];

	this->clone(new_cube);
}

void Cube3x3::rotate_Ub() {
	Cube3x3 new_cube;
	new_cube.clone(*this);

	new_cube.cube[0][0][0]= this->cube[0][0][2];
	new_cube.cube[0][0][1] = this->cube[0][1][2];
	new_cube.cube[0][0][2] = this->cube[0][2][2];
	new_cube.cube[0][1][2] = this->cube[0][2][1];
	new_cube.cube[0][2][2] = this->cube[0][2][0];
	new_cube.cube[0][2][1] = this->cube[0][1][0];
	new_cube.cube[0][2][0] = this->cube[0][0][0];
	new_cube.cube[0][1][0] = this->cube[0][0][1];

	new_cube.cube[2][0][0] = this->cube[1][0][0];
	new_cube.cube[2][0][1] = this->cube[1][0][1];
	new_cube.cube[2][0][2] = this->cube[1][0][2];

	new_cube.cube[1][0][0] = this->cube[5][2][2];
	new_cube.cube[1][0][1] = this->cube[5][2][1];
	new_cube.cube[1][0][2] = this->cube[5][2][0];

	new_cube.cube[5][2][2] = this->cube[3][0][0];
	new_cube.cube[5][2][1] = this->cube[3][0][1];
	new_cube.cube[5][2][0] = this->cube[3][0][2];

	new_cube.cube[3][0][0] = this->cube[2][0][0];
	new_cube.cube[3][0][1] = this->cube[2][0][1];
	new_cube.cube[3][0][2] = this->cube[2][0][2];

	this->clone(new_cube);
}

void Cube3x3::rotate_U2() {
	this->rotate_U();
	this->rotate_U();
}

void Cube3x3::rotate_Ub2() {
	this->rotate_U2();
}

void Cube3x3::rotate_D() {
	Cube3x3 new_cube;
	new_cube.clone(*this);

	new_cube.cube[4][0][2] = this->cube[4][0][0];
	new_cube.cube[4][1][2] = this->cube[4][0][1];
	new_cube.cube[4][2][2] = this->cube[4][0][2];
	new_cube.cube[4][2][1] = this->cube[4][1][2];
	new_cube.cube[4][2][0] = this->cube[4][2][2];
	new_cube.cube[4][1][0] = this->cube[4][2][1];
	new_cube.cube[4][0][0] = this->cube[4][2][0];
	new_cube.cube[4][0][1] = this->cube[4][1][0];

	new_cube.cube[2][2][0] = this->cube[1][2][0];
	new_cube.cube[2][2][1] = this->cube[1][2][1];
	new_cube.cube[2][2][2] = this->cube[1][2][2];

	new_cube.cube[1][2][0] = this->cube[5][0][2];
	new_cube.cube[1][2][1] = this->cube[5][0][1];
	new_cube.cube[1][2][2] = this->cube[5][0][0];

	new_cube.cube[5][0][2] = this->cube[3][2][0];
	new_cube.cube[5][0][1] = this->cube[3][2][1];
	new_cube.cube[5][0][0] = this->cube[3][2][2];

	new_cube.cube[3][2][0] = this->cube[2][2][0];
	new_cube.cube[3][2][1] = this->cube[2][2][1];
	new_cube.cube[3][2][2] = this->cube[2][2][2];

	this->clone(new_cube);
}

void Cube3x3::rotate_Db() {
	Cube3x3 new_cube;
	new_cube.clone(*this);

	new_cube.cube[4][0][0] = this->cube[4][0][2];
	new_cube.cube[4][0][1] = this->cube[4][1][2];
	new_cube.cube[4][0][2] = this->cube[4][2][2];
	new_cube.cube[4][1][2] = this->cube[4][2][1];
	new_cube.cube[4][2][2] = this->cube[4][2][0];
	new_cube.cube[4][2][1] = this->cube[4][1][0];
	new_cube.cube[4][2][0] = this->cube[4][0][0];
	new_cube.cube[4][1][0] = this->cube[4][0][1];

	new_cube.cube[1][2][0] = this->cube[2][2][0];
	new_cube.cube[1][2][1] = this->cube[2][2][1];
	new_cube.cube[1][2][2] = this->cube[2][2][2];

	new_cube.cube[5][0][2] = this->cube[1][2][0];
	new_cube.cube[5][0][1] = this->cube[1][2][1];
	new_cube.cube[5][0][0] = this->cube[1][2][2];

	new_cube.cube[3][2][0] = this->cube[5][0][2];
	new_cube.cube[3][2][1] = this->cube[5][0][1];
	new_cube.cube[3][2][2] = this->cube[5][0][0];

	new_cube.cube[2][2][0] = this->cube[3][2][0];
	new_cube.cube[2][2][1] = this->cube[3][2][1];
	new_cube.cube[2][2][2] = this->cube[3][2][2];

	this->clone(new_cube);
}

void Cube3x3::rotate_D2() {
	this->rotate_D();
	this->rotate_D();
}

void Cube3x3::rotate_Db2() {
	this->rotate_D2();
}

void Cube3x3::rotate_B() {
	Cube3x3 new_cube;
	new_cube.clone(*this);

	new_cube.cube[5][0][2] = this->cube[5][0][0];
	new_cube.cube[5][1][2] = this->cube[5][0][1];
	new_cube.cube[5][2][2] = this->cube[5][0][2];
	new_cube.cube[5][2][1] = this->cube[5][1][2];
	new_cube.cube[5][2][0] = this->cube[5][2][2];
	new_cube.cube[5][1][0] = this->cube[5][2][1];
	new_cube.cube[5][0][0] = this->cube[5][2][0];
	new_cube.cube[5][0][1] = this->cube[5][1][0];

	new_cube.cube[1][2][0] = this->cube[0][0][0];
	new_cube.cube[1][1][0] = this->cube[0][0][1];
	new_cube.cube[1][0][0] = this->cube[0][0][2];

	new_cube.cube[4][2][0] = this->cube[1][0][0];
	new_cube.cube[4][2][1] = this->cube[1][1][0];
	new_cube.cube[4][2][2] = this->cube[1][2][0];

	new_cube.cube[3][2][2] = this->cube[4][2][0];
	new_cube.cube[3][1][2] = this->cube[4][2][1];
	new_cube.cube[3][0][2] = this->cube[4][2][2];

	new_cube.cube[0][0][0] = this->cube[3][0][2];
	new_cube.cube[0][0][1] = this->cube[3][1][2];
	new_cube.cube[0][0][2] = this->cube[3][2][2];

	this->clone(new_cube);
}

void Cube3x3::rotate_Bb() {
	Cube3x3 new_cube;
	new_cube.clone(*this);

	new_cube.cube[5][0][0] = this->cube[5][0][2];
	new_cube.cube[5][0][1] = this->cube[5][1][2];
	new_cube.cube[5][0][2] = this->cube[5][2][2];
	new_cube.cube[5][1][2] = this->cube[5][2][1];
	new_cube.cube[5][2][2] = this->cube[5][2][0];
	new_cube.cube[5][2][1] = this->cube[5][1][0];
	new_cube.cube[5][2][0] = this->cube[5][0][0];
	new_cube.cube[5][1][0] = this->cube[5][0][1];

	new_cube.cube[0][0][0] = this->cube[1][2][0];
	new_cube.cube[0][0][1] = this->cube[1][1][0];
	new_cube.cube[0][0][2] = this->cube[1][0][0];

	new_cube.cube[1][0][0] = this->cube[4][2][0];
	new_cube.cube[1][1][0] = this->cube[4][2][1];
	new_cube.cube[1][2][0] = this->cube[4][2][2];

	new_cube.cube[4][2][0] = this->cube[3][2][2];
	new_cube.cube[4][2][1] = this->cube[3][1][2];
	new_cube.cube[4][2][2] = this->cube[3][0][2];

	new_cube.cube[3][0][2] = this->cube[0][0][0];
	new_cube.cube[3][1][2] = this->cube[0][0][1];
	new_cube.cube[3][2][2] = this->cube[0][0][2];

	this->clone(new_cube);
}

void Cube3x3::rotate_B2() {
	this->rotate_F();
	this->rotate_F();
}

void Cube3x3::rotate_Bb2() {
	this->rotate_F2();
}

void Cube3x3::rotate_M() {
	Cube3x3 new_cube;
	new_cube.clone(*this);

	new_cube.cube[2][0][1] = this->cube[0][0][1];
	new_cube.cube[2][1][1] = this->cube[0][1][1];
	new_cube.cube[2][2][1] = this->cube[0][2][1];

	new_cube.cube[4][0][1] = this->cube[2][0][1];
	new_cube.cube[4][1][1] = this->cube[2][1][1];
	new_cube.cube[4][2][1] = this->cube[2][2][1];

	new_cube.cube[5][0][1] = this->cube[4][0][1];
	new_cube.cube[5][1][1] = this->cube[4][1][1];
	new_cube.cube[5][2][1] = this->cube[4][2][1];

	new_cube.cube[0][0][1] = this->cube[5][0][1];
	new_cube.cube[0][1][1] = this->cube[5][1][1];
	new_cube.cube[0][2][1] = this->cube[5][2][1];

	this->clone(new_cube);
}

void Cube3x3::rotate_Mb() {
	Cube3x3 new_cube;
	new_cube.clone(*this);

	new_cube.cube[0][0][1] = this->cube[2][0][1];
	new_cube.cube[0][1][1] = this->cube[2][1][1];
	new_cube.cube[0][2][1] = this->cube[2][2][1];

	new_cube.cube[2][0][1] = this->cube[4][0][1];
	new_cube.cube[2][1][1] = this->cube[4][1][1];
	new_cube.cube[2][2][1] = this->cube[4][2][1];

	new_cube.cube[4][0][1] = this->cube[5][0][1];
	new_cube.cube[4][1][1] = this->cube[5][1][1];
	new_cube.cube[4][2][1] = this->cube[5][2][1];

	new_cube.cube[5][0][1] = this->cube[0][0][1];
	new_cube.cube[5][1][1] = this->cube[0][1][1];
	new_cube.cube[5][2][1] = this->cube[0][2][1];

	this->clone(new_cube);
}

void Cube3x3::rotate_M2() {
	this->rotate_M();
	this->rotate_M();
}

void Cube3x3::rotate_Mb2() {
	this->rotate_M2();
}

void Cube3x3::rotate_E() {
	Cube3x3 new_cube;
	new_cube.clone(*this);

	new_cube.cube[2][1][0] = this->cube[1][1][0];
	new_cube.cube[2][1][1] = this->cube[1][1][1];
	new_cube.cube[2][1][2] = this->cube[1][1][2];

	new_cube.cube[3][1][0] = this->cube[2][1][0];
	new_cube.cube[3][1][1] = this->cube[2][1][1];
	new_cube.cube[3][1][2] = this->cube[2][1][2];

	new_cube.cube[5][1][2] = this->cube[3][1][0];
	new_cube.cube[5][1][1] = this->cube[3][1][1];
	new_cube.cube[5][1][0] = this->cube[3][1][2];

	new_cube.cube[1][1][0] = this->cube[5][1][2];
	new_cube.cube[1][1][1] = this->cube[5][1][1];
	new_cube.cube[1][1][2] = this->cube[5][1][0];

	this->clone(new_cube);
}

void Cube3x3::rotate_Eb() {
	Cube3x3 new_cube;
	new_cube.clone(*this);

	new_cube.cube[1][1][0] = this->cube[2][1][0];
	new_cube.cube[1][1][1] = this->cube[2][1][1];
	new_cube.cube[1][1][2] = this->cube[2][1][2];

	new_cube.cube[2][1][0] = this->cube[3][1][0];
	new_cube.cube[2][1][1] = this->cube[3][1][1];
	new_cube.cube[2][1][2] = this->cube[3][1][2];

	new_cube.cube[3][1][0] = this->cube[5][1][2];
	new_cube.cube[3][1][1] = this->cube[5][1][1];
	new_cube.cube[3][1][2] = this->cube[5][1][0];

	new_cube.cube[5][1][2] = this->cube[1][1][0];
	new_cube.cube[5][1][1] = this->cube[1][1][1];
	new_cube.cube[5][1][0] = this->cube[1][1][2];

	this->clone(new_cube);
}

void Cube3x3::rotate_E2() {
	this->rotate_E();
	this->rotate_E();
}

void Cube3x3::rotate_Eb2() {
	this->rotate_E2();
}

void Cube3x3::rotate_S() {
	Cube3x3 new_cube;
	new_cube.clone(*this);

	new_cube.cube[3][0][1] = this->cube[0][1][0];
	new_cube.cube[3][1][1] = this->cube[0][1][1];
	new_cube.cube[3][2][1] = this->cube[0][1][2];

	new_cube.cube[4][1][2] = this->cube[3][0][1];
	new_cube.cube[4][1][1] = this->cube[3][1][1];
	new_cube.cube[4][1][0] = this->cube[3][2][1];

	new_cube.cube[1][2][1] = this->cube[4][1][2];
	new_cube.cube[1][1][1] = this->cube[4][1][1];
	new_cube.cube[1][0][1] = this->cube[4][1][0];

	new_cube.cube[0][1][2] = this->cube[1][0][1];
	new_cube.cube[0][1][1] = this->cube[1][1][1];
	new_cube.cube[0][1][0] = this->cube[1][2][1];

	this->clone(new_cube);
}

void Cube3x3::rotate_Sb() {
	Cube3x3 new_cube;
	new_cube.clone(*this);

	new_cube.cube[0][1][0] = this->cube[3][0][1];
	new_cube.cube[0][1][1] = this->cube[3][1][1];
	new_cube.cube[0][1][2] = this->cube[3][2][1];

	new_cube.cube[3][0][1] = this->cube[4][1][2];
	new_cube.cube[3][1][1] = this->cube[4][1][1];
	new_cube.cube[3][2][1] = this->cube[4][1][0];

	new_cube.cube[4][1][2] = this->cube[1][2][1];
	new_cube.cube[4][1][1] = this->cube[1][1][1];
	new_cube.cube[4][1][0] = this->cube[1][0][1];

	new_cube.cube[1][0][1] = this->cube[0][1][2];
	new_cube.cube[1][1][1] = this->cube[0][1][1];
	new_cube.cube[1][2][1] = this->cube[0][1][0];

	this->clone(new_cube);
}

void Cube3x3::rotate_S2() {
	this->rotate_S();
	this->rotate_S();
}

void Cube3x3::rotate_Sb2() {
	this->rotate_S2();
}

void Cube3x3::rotate_X() {
	this->rotate_Lb();
	this->rotate_Mb();
	this->rotate_R();
}

void Cube3x3::rotate_Xb() {
	this->rotate_L();
	this->rotate_M();
	this->rotate_Rb();
}

void Cube3x3::rotate_X2() {
	this->rotate_X();
	this->rotate_X();
}

void Cube3x3::rotate_Xb2() {
	this->rotate_X2();
}

void Cube3x3::rotate_Y() {
	this->rotate_U();
	this->rotate_Eb();
	this->rotate_Db();
}

void Cube3x3::rotate_Yb() {
	this->rotate_Ub();
	this->rotate_E();
	this->rotate_D();
}

void Cube3x3::rotate_Y2() {
	this->rotate_Y();
	this->rotate_Y();
}

void Cube3x3::rotate_Yb2() {
	this->rotate_Y2();
}

void Cube3x3::rotate_Z() {
	this->rotate_F();
	this->rotate_S();
	this->rotate_Bb();
}

void Cube3x3::rotate_Zb() {
	this->rotate_Fb();
	this->rotate_Sb();
	this->rotate_B();
}

void Cube3x3::rotate_Z2() {
	this->rotate_Z();
	this->rotate_Z();
}

void Cube3x3::rotate_Zb2() {
	this->rotate_Z2();
}