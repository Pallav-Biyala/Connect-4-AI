#include <iostream>
#include <bits/stdc++.h>
#include "Board.cpp"
using namespace std;

class Connect_4_AI{
private:
    char AI;
    char HUMAN;
    long long nodes;
public:
    Connect_4_AI(char ai_token){
        AI = ai_token;
        HUMAN = (AI == 'X') ? 'O' : 'X';
        nodes = 0; // this is just to compare Alpha beta pruning with brute force minimax

        // now we will do alpha beta pruning. if we got to know AI current score i.e., alpha score in a branch is lesser than beta score, then human definetly wont pick that, so dont explore that branch. by this way our search becomes faster and code becomes optmized
        // alpha means best score of AI
        // beta means best score of human
    }
    
    // so now here depth tells us till where we should think of possible moves. if depth is 4, then we think of AI, human, AI, humna
    int minimax(Board &board, int depth, int alpha, int beta, bool maximizingPlayer){
        
        // so maximizing player = true means AI turn otw it false means human turn. 
        nodes++;
        // Base Cases
        if (board.isWin(AI)){
            return 1000000 + depth;
        }

        if (board.isWin(HUMAN)){
            return -1000000 - depth;
        }

        if (board.isDraw()){
            return 0;
        }

        if (depth == 0){
            return evaluateBoard(board);
        }
        
        // Recursive Case
        if (maximizingPlayer){
            int best_score = INT_MIN;
            // AI's turn, so lets find all possible moves:
            vector<int> moves = board.MoveOrdering();
            for (auto col: moves){
                board.drop(col, AI);
                int score = minimax(board, depth-1, alpha, beta, false);
                board.undo(col); // backtracking

                best_score = max(best_score, score);
                alpha = max(alpha, best_score);

                // if alpha>= beta break as that branch is not worth to explore as human is already losing there
                if (alpha >= beta){
                    break;
                }
            }
            return best_score;
        }
        else{
            int best_score = INT_MAX;
            // Human's turn so lets find all possible moves that human can do
            vector<int> moves = board.MoveOrdering();

            for (auto col: moves){
                board.drop(col, HUMAN);
                int score = minimax(board, depth-1,alpha, beta, true);
                board.undo(col);

                best_score = min(best_score, score);
                beta = min(beta, best_score);

                // if alpha>= beta break as that branch is not worth to explore as human is already losing there
                if (alpha >= beta){
                    break;
                }
            }
            return best_score;
        }
    }

    // now we need a function to tell AI the best move
    int getBestMove(Board &board, int depth){
        nodes = 0;
        int best_score = INT_MIN;
        int best_col = -1;

        vector<int> moves = board.MoveOrdering();

        for (auto col: moves){
            board.drop(col, AI);
            int score = minimax(board, depth-1, INT_MIN, INT_MAX, false);
            board.undo(col);

            if (score > best_score){
                best_score = score;
                best_col = col;
            }
        }
        return best_col;
    }

    // so now we need evaluate function to give points for wise as well as wrong mvoes
    int evaluateWindow(const vector<char>& window, int connect) {
        int score = 0;
        int ai_count = 0;
        int human_count = 0;
        int empty_count = 0;

        for (char cell : window) {
            if (cell == AI) ai_count++;
            else if (cell == HUMAN) human_count++;
            else empty_count++;
        }

        // AI moves
        if (ai_count == connect) {
            score += 1000000; // Instant Win
        } 
        else if (ai_count > 0 && human_count == 0) {
            // If the window only contains AI tokens and empty spaces, it's a valid setup.
            // We score it exponentially based on how close it is to filling the window! By this way we can handle more than connect 4 cases too
            // e.g., 2 tokens = 10 points, 3 tokens = 100 points, 4 tokens = 1000 points
            score += (int)pow(10, ai_count); 
        }

        // human's move
        if (human_count == connect) {
            score -= 1000000; // Instant Loss
        } 
        else if (human_count == connect - 1 && empty_count == 1) {
            score -= 50000; // MUST BLOCK! One token away from winning.
        }
        else if (human_count > 0 && ai_count == 0) {
            // Human is building a setup, penalize the AI exponentially
            score -= (int)pow(10, human_count);
        }

        return score;
    }

    int evaluateBoard(Board &board){
        int total_score = 0;
        int r = board.getRows();
        int c = board.getCols();
        int connect = board.getConnect();
        // so we create window of size 4 and check all possible values
        
        // horizontally
        for (int i = 0; i<r; ++i){
            for (int j = 0; j<= c-connect; ++j){
                vector<char> window;
                for (int k = 0; k< connect ;++k) window.push_back(board.get(i,j+k));
                total_score += evaluateWindow(window, connect);
            }
        }

        // vertically
        for (int j = 0; j<c; ++j){
            for (int i = 0; i <= r-connect; ++i){
                vector<char> window;
                for (int k = 0; k<connect; ++k) window.push_back(board.get(i+k,j));
                total_score += evaluateWindow(window, connect);
            }
        }

        // right diagonally
        for (int i = 0; i<= r-connect; ++i){
            for (int j = 0; j<= c-connect; ++j){
                vector<char> window;
                for (int k = 0; k<connect; ++k) window.push_back(board.get(i+k, j+k));
                total_score += evaluateWindow(window, connect);
            }
        }

        // left diagonally (if connect 4 then left diagonal possible from 3rd row so connect -1)
        for (int i = connect-1; i < r; ++i){
            for (int j = 0; j<= c-connect; ++j){
                vector<char> window;
                for (int k = 0; k<connect; ++k) window.push_back(board.get(i-k, j+k));
                total_score += evaluateWindow(window, connect);
            }
        }

        // in connect games, center have high chances to win. so we cna give bonus if its in center
        for (int i = 0; i < r; ++i){
            if (board.get(i, c/2) == AI) total_score += 4; // small bonus
        }
        return total_score;
    }

    long long getNodes(){
        return nodes;
    }

};

// int main() {
//     Board game;
//     cout<<"Welcome to the Connect - 4 Game. X plays first. To play the game just select your column number and token will be dropped there itself!"<<endl;

//     cout<<"Select Your token"<<endl;
//     char human_token; 
//     char AI_token;

//     char curr_player;
//     while (true){
//         cin>>human_token;
//         if (human_token == 'X'){
//             AI_token = 'O';
//             curr_player = human_token;
//         }
//         else if (human_token == 'O'){
//             AI_token = 'X';
//             curr_player = AI_token;
//         }
//         else{
//             cout<<"Invalid Token Selected. Please choose either of X or O only."<<endl;
//             continue;
//         }
//         break;
//     }

//     Connect_4_AI ai(AI_token);

//     while (true){
//         game.print();
//         if (curr_player == AI_token){
//             cout<<"AI is thinking:"<<endl;
//         }
//         else{
//             cout<<"Your turn:"<<endl;
//         }
        
//         int col;
//         if (curr_player == AI_token){
//             col = ai.getBestMove(game, 8);
//             cout<<"AI played column "<<col<<"\n";
//             cout<<"Nodes searched = "<<ai.getNodes()<<"\n";
//         }
//         else{
//             cin>>col;
//         }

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

//         curr_player = (curr_player == human_token) ? AI_token : human_token;
//         cout<<endl;
//     }
//     return 0;
// }