#include <iostream>

void DrawBoard(const char board[]);
bool ValidChoice(int choice, char board[]);
char CheckWin(char board[]);
bool CheckDraw(int turncount);
void ResetBoard(char board[]);

int main() {
	char board[9] = {'1','2','3','4','5','6','7','8','9'};

	bool isRunning = true;
	char turn ='X';
	bool gameEnded = false;
	int turnCount = 0;

	std::cout << "Welcome to console tic tac toe" << std::endl;


	while (isRunning) {
		std::cout << "This turn " << turn <<" chooses a place : \n-------------\n";
		DrawBoard(board);
		
		int choice;
		std::cin.clear();
		std::cin >> choice;

		if (!ValidChoice(choice,board)) {
			std::cout << "Invalid place,try again" << std::endl;
			continue;
		}
		
		board[choice-1] = turn;
		
		
		char winner = CheckWin(board);
		bool draw = CheckDraw(turnCount);

		if (winner != 0) {
			std::cout << winner << " won." << std::endl;
			gameEnded = true;
		}
		else if (draw) {
			std::cout << "Draw." << std::endl;
			gameEnded = true;
		}

		//Restaring game/moving forward
		if (gameEnded) {
			std::cout << "1.) Quit game\n2.) Restart game" << std::endl;
			int option;
			std::cin >> option;
			if (option == 1)
			{
				isRunning = false;
			}
			else {
				ResetBoard(board);
				gameEnded = false;
			}
			turnCount = 0;
		}
		else {
			turnCount++;
			turn = 'X' + 'O' - turn;  // if the turn is X: X + O - X = O and if the turn is O: X + O - O = X
		}	
	}
}

void DrawBoard(const char board[]) {
	for (int i = 0; i < 9; i++) {
		std::cout << "| " << board[i] << " ";
		if (i % 3 == 2) {
			std::cout << "|\n-------------\n";
		}
	}

}

bool ValidChoice(int choice, char board[]) {
	if (choice > 9 || choice < 1 || board[choice - 1] == 'X' || board[choice - 1] == 'O')
		return false;
	else {
		return true;
	}
}

char CheckWin(char board[]) {
	for (int i = 0; i < 3; i++) {
		if (board[i * 3] == board[i * 3 + 1] && board[i * 3 + 2] == board[i * 3]) //Horizontal checking
		{
			return board[i * 3];
		}
		else if (board[i] == board[i + 3] && board[i + 6] == board[i]) { //Vertical checking
			return board[i];
		}
		else if (i != 1 && board[i] == board[4] && board[8 - i] == board[i]) { //Diagonal chechking
			return board[i];
		}
	}
	return 0;
}

bool CheckDraw(int turncount) {
	return turncount == 8;
}

void ResetBoard(char board[]) { 
	for (int i = 0; i < 9; i++) {
		board[i] = i + '1';
	}
}