#include <iostream>
#include <bits/stdc++.h>
using namespace std;

class Board{
private:
    // so lets make a board of size 6*7
    vector<vector<char>> board;
    static const int ROWS = 6;
    static const int COLS = 7;
    static const int CONNECT = 4;

public:
    Board(){
        board = vector<vector<char>>(ROWS, vector<char> (COLS, '.'));
    }

    // so firstly lets create function to print board
    void print(){
        for (int i = 0; i<COLS; ++i){
            cout<<i<<" ";
        }
        cout<< "\n-------------------\n";
        for (int i = 0; i<ROWS; ++i){
            for (int j = 0; j<COLS; ++j){
                cout<< board[i][j]<<" ";
            }
            cout<<endl;
        }
    }

    // so now we write drop piece, when any player plays a turn. so a player can choose only column. true means player made valid move. false means made wrong move
    bool drop(int column, char token){
        if (column < 0 || column >=COLS) return false;
        // so now we start from bottom most row and see where its empty in the given column
        for (int i = ROWS-1; i>=0; --i){
            if (board[i][column] == '.'){
                board[i][column] = token;
                return true;
            }
        }
        return false; // we shouldnt reach here if all play wisely
    }

    bool isWin(char token){
        // since cells are fixed, we can just brute force
        for (int i = 0; i<ROWS; ++i){
            for (int j = 0; j<COLS; ++j){
                if (board[i][j] == token){
                    // now we need to check if anywhere we got a 4 join?
                    // horizontally
                    int count = 0;
                    for (int k = j; k < j+CONNECT; ++k){
                        if (k >= COLS){
                            break;
                        }
                        else if (board[i][k] != token){
                            break;
                        }
                        else{
                            count++;
                        }
                    }
                    if (count == CONNECT) return true;
                    
                    count = 0;
                    // vertically
                    for (int k = i; k< i+CONNECT; ++k){
                        if (k >= ROWS){
                            break;
                        }
                        else if (board[k][j] != token){
                            break;
                        }
                        else{
                            count++;
                        }
                    }
                    if (count == CONNECT) return true;

                    // right diagonally
                    count = 0;
                    for (int k = 0; k<CONNECT; ++k){
                        if (i+k >= ROWS || j+k >= COLS){
                            break;
                        }
                        else if (board[i+k][j+k] != token){
                            break;
                        }
                        else{
                            count++;
                        }
                    }
                    if (count == CONNECT) return true;

                    // left diagonally
                    count = 0;
                    for (int k = 0; k<CONNECT; ++k){
                        if (i - k < 0 || j + k >=COLS){
                            break;
                        }
                        else if (board[i-k][j+k] != token){
                            break;
                        }
                        else{
                            count++;
                        }
                    }
                    if (count == CONNECT) return true;
                }
            }
        }
        return false;
    }

    bool isValidMove(int col){
        if (col < 0 || col >= COLS) return false;
        return board[0][col] == '.';
    }

    vector<int> getValidMoves(){
        // so valid moves included the columns where we can place a token
        vector<int> moves;
        for (int i = 0; i<COLS; ++i){
            if (isValidMove(i)) moves.push_back(i);
        }
        return moves;
    }

    bool isDraw(){
        return getValidMoves().empty() && !isWin('X') && !isWin('O');
    }

    int getRows() const { return ROWS; }
    int getCols() const { return COLS; }
    int getConnect() const { return CONNECT; }
    char get(int r, int c) const { return board[r][c]; }

    bool undo(int col){
        if (col <0 || col >= COLS) return false;
        for (int i = 0; i<ROWS; ++i){
            if (board[i][col] != '.'){
                board[i][col] = '.';
                return true;
            }
        }
        return false;
    }

    vector<int> MoveOrdering(){
        // so we have COLS no. of columns. so in connect game, center columns are more powerful and have higher chance of winning. so for that instead of searching from 0 1 2... we focus first on center and then goes left right. so if we have 7 columns we can search like 3 2 4 1 5 0 6. hence center focused more and then later. This function will be helpful for AI to perform moves
        vector<int> moves;
        int mid = COLS/2;
        if (isValidMove(mid)) moves.push_back(mid);

        for (int d = 1; d<=mid; ++d){
            // first insert left
            if (mid - d >=0 && isValidMove(mid-d)) moves.push_back(mid-d);
            
            // then insert right
            if (mid + d< COLS && isValidMove(mid+d)) moves.push_back(mid+d);
        }
        
        return moves;
    }
};

// int main()
// {
//     Board game;
//     cout<<"Welcome to the Connect - 4 Game. X plays first. To play the game just select your column number and token will be dropped there itself!"<<endl;

//     char curr_player = 'X';
//     while (true){
//         game.print();
//         if (curr_player == 'X'){
//             cout<<"Player X's turn:"<<endl;
//         }
//         else{
//             cout<<"Player O's turn:"<<endl;
//         }
        
//         int col; cin>>col;

//         // so now we drop token
//         if (!game.drop(col, curr_player)){
//             // wrong move
//             cout<<"Invalid Move! Please try again!";
//             continue;
//         }
        

//         // now we check if current player won or not
//         if (game.isWin(curr_player)){
//             game.print();
//             cout<<"Player "<<curr_player<<" wins!\n";
//             break;
//         }

//         // check if its a draw?
//         else if (game.isDraw()){
//             game.print();
//             cout<<"The game ended in a draw!\n";
//             break;
//         }

//         curr_player = (curr_player == 'X') ? 'O' : 'X';
//         cout<<endl;
//     }
//     return 0;
// }