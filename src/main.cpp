#include <iostream>

int main() {
	char board[9] = {'1','2','3','4','5','6','7','8','9'};

	bool isRunning = true;
	char turn ='X';
	int turncount = 0;
	std::cout << "Welcome to console tic tac toe" << std::endl;


	while (isRunning) {
		std::cout << "This turn " << turn <<" chooses a place : \n-------------\n";
		
		for (int i = 0; i < 9; i++) {
			std::cout << "| " << board[i] << " ";
			if (i%3==2) {
				std::cout << "|\n-------------\n";
			}
		}
		
		int choice;
		std::cin.clear();
		std::cin >> choice;
		if (choice > 9 || choice < 1 || board[choice - 1] == 'X' || board[choice - 1] == 'O') {
			std::cout << "Invalid place,try again" << std::endl;
			continue;
		}
		board[choice-1] = turn;
		for (int i = 0; i < 3; i++) {
			if (board[i * 3] == board[i * 3 + 1] && board[i * 3 + 2] == board[i * 3]) //Horizontal checking
			{
				std::cout << board[i * 3] << " won." << std::endl;
				std::cout << "1.) Quit game\n2.) Restart game" << std::endl;
				int option;
				std::cin >> option;
				if (option == 1)
				{
					isRunning = false;
				}
				else {
					for (int i = 0; i < 9; i++) {
						board[i] = i + '1';
					}
					turncount = -1;
				}
			}
			if (board[i] == board[i + 3] && board[i + 6] == board[i]) { //Vertical checking
				std::cout << board[i] << " won." << std::endl;
				std::cout << "1.) Quit game\n2.) Restart game" << std::endl;
				int option;
				std::cin >> option;
				if (option == 1)
				{
					isRunning = false;
				}
				else {
					for (int i = 0; i < 9; i++) {
						board[i] = i + '1';
					}
					turncount = -1;
				}
			}
			if (i != 1 && board[i] == board[4] && board[8 - i] == board[i]) { //diagonal chechking
				std::cout << board[i] << " won." << std::endl;
				std::cout << "1.) Quit game\n2.) Restart game" << std::endl;
				int option;
				std::cin >> option;
				if (option == 1)
				{
					isRunning = false;
				}
				else{
					for (int i = 0; i < 9; i++) {
						board[i] = i + '1';
					}
					turncount = -1;
				}

			}
		}
		turncount++;
		if(turncount == 9){
			std::cout << "Draw.";
			std::cout << "1.) Quit game\n2.) Restart game" << std::endl;
			int option;
			std::cin >> option;
			if (option == 1)
			{
				isRunning = false;
			}
			else {
				for (int i = 0; i < 9; i++) {
					board[i] = i + '1';
				}
				turncount = 0;
			}
		}
		turn = 'X' + 'O' - turn;  // if the turn is X: X + O - X = O and if the turn is O: X + O - O = X
	}
}