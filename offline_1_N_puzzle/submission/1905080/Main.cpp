#include<bits/stdc++.h>
#include "Puzzle.cpp"
using namespace std;

int inversionCount(int** arr, int n){
    int dummy[n*n];
    int count = 0;
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
           dummy[n*i + j] = arr[i][j];
        }
    }

    for(int i = 0; i < n*n; i++){
        for(int j = i + 1; j < n*n; j++){
            if(dummy[i] != 0){
                if(dummy[j] != 0 && dummy[i] > dummy[j])
                count++;
            }
        }
    }

    return count;
}

Puzzle* newPuzzles(Puzzle* puzzle, int r, int c, int newR, int newC, int n){
    int** parentArray = puzzle->getArray();
    int** newArr = new int*[n];

        for(int j = 0; j < n; j++){
            newArr[j] = new int[n];
        }

        for(int j = 0; j < n; j++){
            for(int k = 0; k < n; k++){
            newArr[j][k] = parentArray[j][k];
            }
        }

        newArr[r][c] = newArr[newR][newC];
        newArr[newR][newC] = 0;

        Puzzle* puz = new Puzzle(newArr, n);
        puz->setParent(puzzle);
        puz->setPriorityFunction();
        return puz;
}

void nextStates(priority_queue<Puzzle*, vector<Puzzle*>, Compare>& pq, Puzzle* puzzle, int n){
    int r = puzzle->getBlankRow();
    int c = puzzle->getBlankCol();
    if(r + 1 < n){
        pq.push(newPuzzles(puzzle, r, c, r + 1, c, n));
    }
    if(r - 1 >= 0){
       pq.push(newPuzzles(puzzle, r, c, r - 1, c, n));
    }
    if(c + 1 < n){
       pq.push(newPuzzles(puzzle, r, c, r, c + 1, n));
    }
    if(c - 1 >= 0){
        pq.push(newPuzzles(puzzle, r, c, r, c - 1, n));
    }

}

void printPath(Puzzle* puz){
    if(puz == NULL)
    return;
    printPath(puz->getParent());
    puz->printArray();
    return;
}

void AStarAlgo(Puzzle* puzzle, int n){
    priority_queue<Puzzle*, vector<Puzzle*>, Compare> pq;
    pq.push(puzzle);

    while(!pq.empty()){
        Puzzle* puz = pq.top();
        if(puz->getHammingdis() == 0)
        {
        cout << "Minimum number of moves = " << puz->getFunctionCost() << endl;
        printPath(puz);
        pq.pop();
        return;
        }
        pq.pop();
        nextStates(pq, puz, n);
    }
    return;
}

int main(){
    cout << "give puzzle" << endl;
    int** arr;
    int n;
    cin >> n;
    arr = new int*[n];
    int rowPos;

    for(int i = 0; i < n; i++){
        arr[i] = new int[n];
    }

    cout << "give input\n";

    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            cin >> arr[i][j];
            if(arr[i][j] == 0)
                rowPos = i;
        }
    }

    int count = inversionCount(arr, n);
    // cout << count << endl;

    if(n%2 == 1){
        if(count%2 == 0){
            cout << "Puzzle Solvable" << endl;
            Puzzle* puz = new Puzzle(arr, n);
            puz->setPriorityFunction();
            AStarAlgo(puz, n);
        }
        else{
            cout << "Puzzle not solvable" << endl;
        }
    }
    else{
        int x = count + (n - 1) - rowPos;
        if(x%2 == 0){
            cout << "Puzzle Solvable" << endl;
            Puzzle* puz = new Puzzle(arr, n);
            puz->setPriorityFunction();
            AStarAlgo(puz, n);
        }
        else{
            cout << "Puzzle not solvable" << endl;
        }
    }

    return 0;
}