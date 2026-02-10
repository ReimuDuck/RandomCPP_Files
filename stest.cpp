#include <cstdlib>
#include <iostream>
#include <chrono>
#include <ctime>
using namespace std;

class Board{
    private:
    int board[3][3];
    int print[3][3];
    public:

    void intBoard(){
        for(int i=0; i < 3; i++){
            for(int j=0; j<3; j++){
                board[i][j] = 0;
            }
        }
    }
    void interpretArr(){
        for(int i=0; i < 3; i++){
            for(int j=0; j<3; j++){
                if(board[i][j] == 0){print[i][j] = 46; }
                else if(board[i][j]== 1){print[i][j] = 88; }
                else if(board[i][j]== 2){print[i][j] = 79; }
                //cout << board[i][j] << " " << print[i][j] << " <<";
            }
        }
    }
    void printBoard(){
        system("cls"); 
        
        cout <<"______" << endl;
        cout << "[" <<(char)print[0][0] << (char)print[0][1] <<(char)print[0][2] <<"]"<< endl;
        cout << "[" <<(char)print[1][0] <<(char)print[1][1] <<(char)print[1][2]  << "]"<< endl;
        cout << "[" <<(char)print[2][0] <<(char)print[2][1] <<(char)print[2][2]  <<"]"<< endl;
        cout << "______\n";

    }
    bool placeSpot(int x,int y, int who){
        int f = 0 ;
        if(board[x][y] == 0){board[x][y]= who; return true;}
        if(who == 1)cout << "\rInvalid position try again. " ; 

        return false;
    }
    bool isBoardFull() {
        for(int i=0; i<3; i++)
            for(int j=0; j<3; j++)
                if(board[i][j] == 0) return false;
        return true;
    }
    bool check() {
    // Horizontal wins
        for (int i = 0; i < 3; i++) {
            if (board[i][0] != 0 &&
                board[i][0] == board[i][1] &&
                board[i][1] == board[i][2]) {
                cout << "\nHorizontal win\n";
                return true;
            }
        }

    // Vertical wins
        for (int j = 0; j < 3; j++) {
            if (board[0][j] != 0 &&
                board[0][j] == board[1][j] &&
                board[1][j] == board[2][j]) {
                cout << "\nVertical win\n";
                return true;
            }
        }

    // Diagonal (top-left → bottom-right)
        if (board[0][0] != 0 &&
            board[0][0] == board[1][1] &&
            board[1][1] == board[2][2]) {
            cout << "\nDiagonal win 1\n";
            return true;
        }

    // Diagonal (top-right → bottom-left)
        if (board[0][2] != 0 &&
            board[0][2] == board[1][1] &&
            board[1][1] == board[2][0]) {
            cout << "\nDiagonal win 2\n";
            return true;
        }

        return false; // No winner yet
    }
    bool botCheck() {
    // Horizontal wins
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == 0) {
                    if ((j == 0 && board[i][1] == board[i][2] && board[i][1] != 0) ||
                    (j == 1 && board[i][0] == board[i][2] && board[i][0] != 0) ||
                    (j == 2 && board[i][0] == board[i][1] && board[i][0] != 0)) {
                        placeSpot(i, j, 2);
                        return true;
                    }
                }
            }
        }

    // Vertical wins
        for (int j = 0; j < 3; j++) {
            for (int i = 0; i < 3; i++) {
                if (board[i][j] == 0) {
                    if ((i == 0 && board[1][j] == board[2][j] && board[1][j] != 0) ||
                    (i == 1 && board[0][j] == board[2][j] && board[0][j] != 0) ||
                    (i == 2 && board[0][j] == board[1][j] && board[0][j] != 0)) {
                        placeSpot(i, j, 2);
                        return true;
                    }
                }
            }
        }

    // Diagonal (top-left → bottom-right)
        for (int k = 0; k < 3; k++) {
            if (board[k][k] == 0) {
                if ((k == 0 && board[1][1] == board[2][2] && board[1][1] != 0) ||
                (k == 1 && board[0][0] == board[2][2] && board[0][0] != 0) ||
                (k == 2 && board[0][0] == board[1][1] && board[0][0] != 0)) {
                    placeSpot(k, k, 2);
                    return true;
                }
            }
        }

    // Diagonal (top-right → bottom-left)
        for (int k = 0; k < 3; k++) {
            int i = k;
            int j = 2 - k;
            if (board[i][j] == 0) {
                if ((k == 0 && board[1][1] == board[2][0] && board[1][1] != 0) ||
                (k == 1 && board[0][2] == board[2][0] && board[0][2] != 0) ||
                (k == 2 && board[0][2] == board[1][1] && board[0][2] != 0)) {
                    placeSpot(i, j, 2);
                    return true;
                }
            }
        }
    bool placed = false;
    while (!placed) {
        srand(time(NULL));
        int x = rand() % 3;
        int y = rand() % 3;
        placed = placeSpot(x, y, 2);
    }

    return false;
}
};
class Game{
    public:
    int x,y;
    Board board;
    Game(){
        startGame();
    }
    void startGame(){
        cout << endl;
        board.intBoard();
        board.interpretArr();
        board.printBoard();
        bool end = false;
        do {
            chooseSpot();
            board.interpretArr();
            board.printBoard();

            if (board.check()) break;   // stop game BEFORE bot moves
            if (board.isBoardFull()) break;

            bot();
            board.interpretArr();
            board.printBoard();

            if (board.check()) break;   // check again after bot move
    }while (true);
        system("cls"); 
    }
    void bot(){

        board.botCheck();
        
    }
    void chooseSpot(){
        bool end = false;
        do{
            cout << "choose x y pos2: ";
            cin >> x >> y;
            end = board.placeSpot(x, y, 1);
        }while(!end);
    }

};

int main(){
    Game game;
    int c;
    do{
        cout << "Again? (1 or 2)";
        cin >> c;
        if( c == 1) game.startGame();
    } while (c == 1);
    

}