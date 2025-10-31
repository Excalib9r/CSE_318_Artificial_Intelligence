#include<bits/stdc++.h>
#include "Node.cpp"

using namespace std;
#define MAX_DEPTH 30
#define INFINITY 2147483647

bool generateMove(int currentbean, int gemcount, bool flag, vector<int>& player1, vector<int>& player2, int& collection1, int& collection2){
    bool returnValue;
    if(flag){
        if(currentbean == 6){
            flag = false;
            collection1 += 1;
            if(gemcount == 1){
                return true;
            }
            else{
                returnValue = generateMove(0, gemcount - 1, flag, player1, player2, collection1, collection2);
            }
        }
        else{
            if(gemcount == 1){
                if(player1[currentbean] == 0 && player2[5 - currentbean] != 0){
                    collection1 = collection1 + 1 + player2[5 - currentbean];
                    player2[5 - currentbean] = 0;
                }
                else{
                    player1[currentbean] += 1;
                }
                return false;
            }
            else{
                player1[currentbean] += 1;
                returnValue = generateMove(currentbean + 1, gemcount - 1, flag, player1, player2, collection1, collection2);
            }
        }
    }
    else{
        if(currentbean == 6){
            flag = true;
            returnValue = generateMove(0, gemcount, flag, player1, player2, collection1, collection2);
        }
        else{
            player2[currentbean] += 1;
            if(gemcount == 1){
                return false;
            }
            else{
                returnValue = generateMove(currentbean + 1, gemcount - 1, flag, player1, player2, collection1, collection2);
            }
        }
    }
    return returnValue;
}

int minimax1(Node node, Node& nextNode, int depth, bool isMaximizer, int alpha, int beta){
    if(node.getComplete()){
        return node.hueristic1();
    }

    if(depth == 10 /* MAX_DEPTH*/){
        return node.hueristic1();// value of the node;
    }

    vector<int> rootplayer1 = node.getPlayer1();
    vector<int> rootplayer2 = node.getPlayer2();

    if(isMaximizer){
        for(int i = 0; i < 6; i++){
            vector<int> player1 = rootplayer1;
            vector<int> player2 = rootplayer2;
            int total1 = node.getCollection1();
            int total2 = node.getCollection2();
            if(rootplayer1[i] != 0){
                player1[i] = 0;
                bool repeat = generateMove(i+1, rootplayer1[i], true, player1, player2, total1, total2);
                Node subNode(player1, player2, total1, total2);
                subNode.setChosenBean(i+1);
                int func_val;
                if(repeat){
                    subNode.setExtraMove(node.getExtraMove() + 1);
                    func_val = minimax1(subNode, nextNode, depth + 1, true, alpha, beta);
                }
                else{
                    func_val = minimax1(subNode, nextNode, depth + 1, false, alpha, beta);
                }
                alpha = max(alpha, func_val);
                if(depth == 0){
                    if(alpha == func_val){
                        nextNode.updateNode(player1, player2, i+1, total1, total2, repeat, subNode.getComplete());
                    }
                }
                if(beta <= alpha)
                    break;
            }
            else
                continue;
        }
        return alpha;
    }
    else{
        for(int i = 0; i < 6; i++){
            vector<int> player1 = rootplayer1;
            vector<int> player2 = rootplayer2;
            int total1 = node.getCollection1();
            int total2 = node.getCollection2();
            if(rootplayer2[i] != 0){
                player2[i] = 0;
                bool repeat = generateMove(i+1, rootplayer2[i], true, player2, player1, total2, total1);
                Node subNode(player1, player2, total1, total2);
                subNode.setChosenBean(i+1);
                int func_val;
                if(repeat){
                    subNode.setExtraMove(node.getExtraMove() + 1);
                    func_val = minimax1(subNode, nextNode, depth + 1, false, alpha, beta);
                }
                else{
                    func_val = minimax1(subNode, nextNode, depth + 1, true, alpha, beta);
                }
                beta = min(beta, func_val);
                if(beta <= alpha)
                    break;
            }
            else
                continue;
        }
        return beta;
    }
}

int minimax2(Node node, Node& nextNode, int depth, bool isMaximizer, int alpha, int beta){
    if(node.getComplete()){
        return node.hueristic2();
    }

    if(depth == 13 /* MAX_DEPTH*/){
        return node.hueristic2();// value of the node;
    }

    vector<int> rootplayer1 = node.getPlayer1();
    vector<int> rootplayer2 = node.getPlayer2();

    if(isMaximizer){
        for(int i = 0; i < 6; i++){
            vector<int> player1 = rootplayer1;
            vector<int> player2 = rootplayer2;
            int total1 = node.getCollection1();
            int total2 = node.getCollection2();
            if(rootplayer1[i] != 0){
                player1[i] = 0;
                bool repeat = generateMove(i+1, rootplayer1[i], true, player1, player2, total1, total2);
                Node subNode(player1, player2, total1, total2);
                subNode.setChosenBean(i+1);
                int func_val;
                if(repeat){
                    func_val = minimax2(subNode, nextNode, depth + 1, true, alpha, beta);
                }
                else{
                    func_val = minimax2(subNode, nextNode, depth + 1, false, alpha, beta);
                }
                alpha = max(alpha, func_val);
                if(depth == 0){
                    if(alpha == func_val){
                        nextNode.updateNode(player1, player2, i+1, total1, total2, repeat, subNode.getComplete());
                    }
                }
                if(beta <= alpha)
                    break;
            }
            else
                continue;
        }
        return alpha;
    }
    else{
        for(int i = 0; i < 6; i++){
            vector<int> player1 = rootplayer1;
            vector<int> player2 = rootplayer2;
            int total1 = node.getCollection1();
            int total2 = node.getCollection2();
            if(rootplayer2[i] != 0){
                player2[i] = 0;
                bool repeat = generateMove(i+1, rootplayer2[i], true, player2, player1, total2, total1);
                Node subNode(player1, player2, total1, total2);
                subNode.setChosenBean(i+1);
                int func_val;
                if(repeat){
                    func_val = minimax2(subNode, nextNode, depth + 1, false, alpha, beta);
                }
                else{
                    func_val = minimax2(subNode, nextNode, depth + 1, true, alpha, beta);
                }
                beta = min(beta, func_val);
                if(beta <= alpha)
                    break;
            }
            else
                continue;
        }
        return beta;
    }
}

void printCurrentBoard(vector<int> player1, vector<int> player2, int collection1, int collection2){
    cout << "\n\n\n";
        cout << "\t\t";
        for(int i = 0; i < 6; i++){
            if(i != 0){
                cout << ", ";
            }
            cout << player1[5 - i];
        }
        cout << endl;
        cout << "Player 1: " << collection1;
        cout << "\t\t\t\t";
        cout << "Player 2: " << collection2 << endl;
        cout << "\t\t";
        for(int i = 0; i < 6; i++){
            if(i != 0){
                cout << ", ";
            }
            cout << player2[i];
        }
        cout << endl;
    cout << "\n\n\n";
}

bool helperPlayyer2(vector<int> player2){
    bool finished = true;
    for(int i = 0; i < player2.size(); i++){
        if(player2[i] != 0)
            finished = false;
    }
    return finished;
}

int main(){
    vector<int> player1{4,4,4,4,4,4};
    vector<int> player2{4,4,4,4,4,4};
    int collection1 = 0;
    int collection2 = 0;
    int extraMove1 = 0;
    int extraMove2 = 0;

    bool error = false;
    bool whichPlayer = true;
    int beanNumber;
    printCurrentBoard(player1, player2, collection1, collection2);
    while(true){
        if(whichPlayer){
            Node rootnode(player1, player2, collection1, collection2);
            rootnode.setExtraMove(extraMove1);
            Node nextNode(player1, player2, collection1, collection2);
            minimax1(rootnode, nextNode, 0, true, -INFINITY, INFINITY);
            cout << "Player 1 choose beanNumber: " << nextNode.getChosenBean() << endl;
            player1 = nextNode.getPlayer1();
            player2 = nextNode.getPlayer2();
            collection1 = nextNode.getCollection1();
            collection2 = nextNode.getCollection2();
            printCurrentBoard(player1, player2, collection1, collection2);
            // _sleep(3000);
            if(!nextNode.getRepeat()){
                whichPlayer = false;
            }
            else{
                extraMove1++;
            }
            if(nextNode.getComplete()){
                break;
            }
        }
        else{
            Node rootnode(player2, player1, collection2, collection1);
            rootnode.setExtraMove(extraMove2);
            Node nextNode(player1, player2, collection1, collection2);
            minimax2(rootnode, nextNode, 0, true, -INFINITY, INFINITY);
            cout << "Player 2 choose beanNumber: " << nextNode.getChosenBean() << endl;
            player1 = nextNode.getPlayer2();
            player2 = nextNode.getPlayer1();
            collection1 = nextNode.getCollection2();
            collection2 = nextNode.getCollection1();
            printCurrentBoard(player1, player2, collection1, collection2);
            // _sleep(3000);
            if(!nextNode.getRepeat()){
                whichPlayer = true;
            }
            else{
                extraMove2++;
            }
            if(nextNode.getComplete()){
                break;
            }
        } 
    }
    if(!error){
        if(collection1 > collection2){
            cout << "Player 1 wins the game. Congrats" << endl;
        }
        else if(collection2 > collection1){
            cout << "Player 2 wins the game. Congrats" << endl;
        }
        else{
            cout << "The game ends in a draw" << endl;
        }
    }
    
}