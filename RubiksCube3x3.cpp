#include <iostream>
#include <vector>
#include "windows.h"
#include "Cube3x3.h"

int main() {
	Cube3x3 myCube;
	myCube.startPosition();

	std::string move;
	std::vector<std::string> moves;

	system("cls");
	myCube.printPos();
	
	std::cout << "Last moves: ";
	for (int i = 0; i < moves.size(); ++i) {
		std::cout << moves[i] << " | ";
	}
	std::cout << std::endl;

	std::cout << "Input move (enter exit to exit): ";
	std::cin >> move;
	if (move == "exit") {
		return 0;
	}
	while (true) {
		while (true) {
			if (myCube.executeMove(move)) {
				moves.push_back(move);
				break;
			}
			else {
				system("cls");
				myCube.printPos();
				std::cout << "Last moves: ";
				for (int i = 0; i < moves.size(); ++i) {
					std::cout << moves[i] << " | ";
				}
				std::cout << std::endl;
				std::cout << "Illegal move, please, reinput  (enter exit to exit): ";
				std::cin >> move;
				if (move == "exit") {
					return 0;
				}
			}
		}
		system("cls");
		myCube.printPos();
		std::cout << "Last moves: ";
		for (int i = 0; i < moves.size(); ++i) {
			std::cout << moves[i] << " | ";
		}
		std::cout << std::endl;
		std::cout << "Input move (enter exit to exit): ";
		std::cin >> move;
		if (move == "exit") {
			return 0;
		}
	}
	myCube.printPos();
	return 0;
}