#include <iostream>
#include <cstdlib>
#include <limits>

using namespace std;

class TicTacToe {
private:
    char board[3][3];
    char currentPlayer;

    void clearScreen() const {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
    }

public:
    TicTacToe() {
        reset();
    }

    void reset() {
        char ch = '1';
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                board[i][j] = ch++;
            }
        }
        currentPlayer = 'X';
    }

    int getPlayerNumber() const {
        return (currentPlayer == 'X') ? 1 : 2;
    }

    void switchPlayer() {
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    void printBoard() const {
        clearScreen();
        cout << "-- Tic Tac Toe -- CSIE@CCU\n";
        cout << "Player 1 (X)  -  Player 2 (O)\n\n";

        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                cout << " " << board[i][j] << " ";
                if (j < 2) cout << "|";
            }
            cout << "\n";
            if (i < 2) cout << "---+---+---\n";
        }
        cout << "\n";
    }

    bool placeMark(int pos) {
        if (pos < 1 || pos > 9) {
            return false;
        }
        int r = (pos - 1) / 3;
        int c = (pos - 1) % 3;
        if (board[r][c] == 'X' || board[r][c] == 'O') {
            return false;
        }
        board[r][c] = currentPlayer;
        return true;
    }

    char checkStatus() const {
        for (int i = 0; i < 3; ++i) {
            if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
                return board[i][0];
            }
            if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
                return board[0][i];
            }
        }

        if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
            return board[0][0];
        }
        if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
            return board[0][2];
        }

        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (board[i][j] != 'X' && board[i][j] != 'O') {
                    return ' ';
                }
            }
        }

        return 'D';
    }
};

int main() {
    TicTacToe game;
    char status = ' ';

    while (status == ' ') {
        game.printBoard();

        int pos = 0;
        bool moved = false;

        while (!moved) {
            cout << "Player " << game.getPlayerNumber() << ", 請輸入「1-9」的數字: ";
            if (!(cin >> pos)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "請重新輸入下一步: \n";
                continue;
            }

            if (game.placeMark(pos)) {
                moved = true;
            } else {
                cout << "請重新輸入下一步: \n";
            }
        }

        status = game.checkStatus();
        if (status == ' ') {
            game.switchPlayer();
        }
    }

    game.printBoard();
    if (status == 'X') {
        cout << "-->Player 1 win\n";
    } else if (status == 'O') {
        cout << "-->Player 2 win\n";
    } else if (status == 'D') {
        cout << "-->Game draw\n";
    }

    return 0;
}
