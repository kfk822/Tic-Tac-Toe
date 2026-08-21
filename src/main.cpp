#include <iostream>

void DrawBoard(const char board[]);
bool ValidChoice(int choice, char board[]);
void CheckWin(char board[], bool& isRunning, int& turncount);
void CheckDraw(char board[], bool& isRunning, int& turncount);
void ResetBoard(char board[], int& turncount);
void EndOfMatch(char board[], bool& isRunning, int& turncount);

int main() {
	char board[9] = {'1','2','3','4','5','6','7','8','9'};

	bool isRunning = true;
	char turn ='X';
	int turncount = 0;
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
		
		CheckWin(board, isRunning, turncount);

		CheckDraw(board, isRunning, turncount);

		turncount++;
		turn = 'X' + 'O' - turn;  // if the turn is X: X + O - X = O and if the turn is O: X + O - O = X
	}
}

void DrawBoard(const char board[]) { //Draws out the board
	for (int i = 0; i < 9; i++) {
		std::cout << "| " << board[i] << " ";
		if (i % 3 == 2) {
			std::cout << "|\n-------------\n";
		}
	}

}

bool ValidChoice(int choice, char board[]) { //Validates users choice
	if (choice > 9 || choice < 1 || board[choice - 1] == 'X' || board[choice - 1] == 'O')
		return false;
	else {
		return true;
	}
}

void CheckWin(char board[], bool& isRunning, int& turncount) { //Checks for win
	char player = 0;
	for (int i = 0; i < 3; i++) {
		if (board[i * 3] == board[i * 3 + 1] && board[i * 3 + 2] == board[i * 3]) //Horizontal checking
		{
			player = board[i * 3];
			break;
		}
		else if (board[i] == board[i + 3] && board[i + 6] == board[i]) { //Vertical checking
			player = board[i];
			break;
		}
		else if (i != 1 && board[i] == board[4] && board[8 - i] == board[i]) { //diagonal chechking
			player = board[i];
			break;
		}
	}
	if (player != 0) {
		std::cout << player << " won." << std::endl;
		EndOfMatch(board, isRunning, turncount);
	}
}

void CheckDraw(char board[], bool& isRunning, int& turncount) { // Checks for draw
	if (turncount == 8) {
		std::cout << "Draw." << std::endl;
		EndOfMatch(board, isRunning, turncount);		
	}
}

void ResetBoard(char board[], int &turncount) { //Resets the boars
	for (int i = 0; i < 9; i++) {
		board[i] = i + '1';
	}
	turncount = -1;
}

void EndOfMatch(char board[], bool& isRunning, int& turncount) {
	std::cout << "1.) Quit game\n2.) Restart game" << std::endl;
	int option;
	std::cin >> option;
	if (option == 1)
	{
		isRunning = false;
	}
	else {
		ResetBoard(board, turncount);
	}
}