#include <iostream>
#include <bits/stdc++.h>
#include "Connect4AI.cpp"
using namespace std;
int main()
{
    cout<<"Welcome everyone to the Connect - 4 Game. This game is inspired by the original board game. So the X plays first. To perform a move, select the column in which you have to move a token and type that as its your move."<<endl;
    char ans = 'Y';
    while (ans == 'Y'){
        cout<<"So will you play against Human or AI? "<<endl;
        cout<<"Type 1 for AI and 2 for Human: "<<endl;
        int opponent; cin>>opponent;
    
        if (opponent == 1){
            Board game;
            // ask for difficulty
            cout<<"What level of difficulty would you like to play?"<<endl;
            cout<<"Type:"<<endl;
            cout<<"1: Easy\n"<<"2: Medium\n"<<"3: Hard\n" <<"4: Impossible\n"<<endl;
            int difficulty;
            int depth = 0;
            while (true){
                cin >> difficulty;
                if (difficulty==1){
                    depth=4;
                    break;
                }
                else if (difficulty==2){
                    depth=6;
                    break;
                }
                else if (difficulty==3){
                    depth=8;
                    break;
                }
                else if (difficulty==4){
                    depth=10;
                    break;
                }
                else{
                    cout<<"Invalid difficulty.\n";
                }
            }

            cout<<"Select Your token"<<endl;
            char human_token; 
            char AI_token;

            char curr_player;
            while (true){
                cin>>human_token;
                if (human_token == 'X'){
                    AI_token = 'O';
                    curr_player = human_token;
                }
                else if (human_token == 'O'){
                    AI_token = 'X';
                    curr_player = AI_token;
                }
                else{
                    cout<<"Invalid Token Selected. Please choose either of X or O only."<<endl;
                    continue;
                }
                break;
            }

            Connect_4_AI ai(AI_token);

            while (true){
                game.print();
                if (curr_player == AI_token){
                    cout<<"AI is thinking:"<<endl;
                }
                else{
                    cout<<"Your turn:"<<endl;
                }
                
                int col;
                if (curr_player == AI_token){
                    col = ai.getBestMove(game, depth);
                    cout<<"AI played column "<<col<<"\n";
                    cout<<"Nodes searched = "<<ai.getNodes()<<"\n";
                }
                else{
                    cin>>col;
                }

                // so now we drop token
                if (!game.drop(col, curr_player)){
                    // wrong move
                    cout<<"Invalid Move! Please try again!";
                    continue;
                }
                

                // now we check if current player won or not
                if (game.isWin(curr_player)){
                    game.print();
                    if(curr_player == AI_token)
                        cout<<"AI wins!\n";
                    else
                        cout<<"You win!\n";
                    break;
                }

                // check if its a draw?
                else if (game.isDraw()){
                    game.print();
                    cout<<"The game ended in a draw!\n";
                    break;
                }

                curr_player = (curr_player == human_token) ? AI_token : human_token;
                cout<<endl;
            }
        }
        else if (opponent == 2){
            Board game;
            char curr_player = 'X';
            while (true){
                game.print();
                if (curr_player == 'X'){
                    cout<<"Player X's turn:"<<endl;
                }
                else{
                    cout<<"Player O's turn:"<<endl;
                }
                
                int col; cin>>col;

                // so now we drop token
                if (!game.drop(col, curr_player)){
                    // wrong move
                    cout<<"Invalid Move! Please try again!";
                    continue;
                }
                

                // now we check if current player won or not
                if (game.isWin(curr_player)){
                    game.print();
                    cout<<"Player "<<curr_player<<" wins!\n";
                    break;
                }

                // check if its a draw?
                else if (game.isDraw()){
                    game.print();
                    cout<<"The game ended in a draw!\n";
                    break;
                }

                curr_player = (curr_player == 'X') ? 'O' : 'X';
                cout<<endl;
            }
        }
        else{
            cout<<"Invalid Input. Please Try Again.";
            continue;
        }
        cout<<"Do you want to play again? (Y/N): ";
        char result; cin>>result;
        ans = toupper(result);
    }
    return 0;
}