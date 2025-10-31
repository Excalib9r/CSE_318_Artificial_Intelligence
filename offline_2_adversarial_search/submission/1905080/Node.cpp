#include<bits/stdc++.h>
using namespace std;
class Node{
    int chosenBean;
    vector<int> player1;
    vector<int> player2;
    int collection1;
    int collection2;
    bool repeat;
    bool complete;
    int player1_stone;
    int player2_stone;
    int extraMove;

    void setComplete(){
        bool temp1 = true;
        bool temp2 = true;
        for(int i = 0;i < player1.size(); i++){
            if(player1[i] != 0){
                temp1 = false;
            }
            if(player2[i] != 0){
                temp2 = false;
            }
        }
        if(temp1 || temp2){
            complete = true;
        }
    }

    void setPlayer_stones(){
        player1_stone = 0;
        for(int i = 0; i < player1.size(); i++){
            player1_stone += player1[i];
        }
        player2_stone = 0;
        for(int i = 0; i < player2.size(); i++){
            player2_stone += player2[i];
        }
    }

    public:
    Node(){
        chosenBean = -1;
        int collection1 = 0;
        int collection2 = 0;
        extraMove = 0;
        repeat = false;
        complete = false;
    }
    Node(vector<int> player1, vector<int> player2, int collection1, int collection2){
        repeat = false;
        complete = false;
        extraMove = 0;
        this->chosenBean = -1;
        this->collection1 = collection1;
        this->collection2 = collection2;
        this->player1 = player1;
        this->player2 = player2;
        setComplete();
        setPlayer_stones();
    }

    void setExtraMove(int cnt){
        this->extraMove = cnt;
    }
    
    int getExtraMove(){
        return this->extraMove;
    }

    void setChosenBean(int chosenBean){
        this->chosenBean = chosenBean;
    }

    int getChosenBean(){
        return this->chosenBean;
    }

    void setRepeat(bool repeat){
        this->repeat = repeat;
    }

    bool getRepeat(){
        return this->repeat;
    }

    bool getComplete(){
        return this->complete;
    }

    void updateNode(vector<int> player1, vector<int> player2, int chosenBean, int collection1, int collection2, bool repeat, bool complete){
        this->chosenBean = chosenBean;
        this->collection1 = collection1;
        this->collection2 = collection2;
        this->player1 = player1;
        this->player2 = player2;
        this->repeat = repeat;
        this->complete = complete;
    }

    int getCollection1(){
        return this->collection1;
    }

    int getCollection2(){
        return this->collection2;
    }

    vector<int> getPlayer1(){
        return this->player1;
    }

    vector<int> getPlayer2(){
        return this->player2;
    }

    int hueristic1(){
        return collection1 - collection2;
    }

    int hueristic2(){
        return 2*(collection1 - collection2) + 7*(player1_stone - player2_stone);
    }

    int hueristic3(){
        return 2*(collection1 - collection2) + 7*(player1_stone - player2_stone) + 3*extraMove;
    }

    int hueristic4(){
        return 0;
    }

    int hueristic5(){
        return 0;
    }

    int hueristic6(){
        return 0;
    }
};