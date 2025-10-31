#include<bits/stdc++.h>

using namespace std;

// storing variables
int local_itr;
int grasp_itr;
int semi_greedy_cut;
int greedy_cut;
int random_cut;
int grasp_best_val;
int local_best_val;

vector<vector<int>> graph;
vector<int> nodes;
int N,M;
double alpha = 0.5;
pair<int, pair<int,int>> MAXW;
int sigmaValue(int, vector<int>&);
int calculateCut(vector<int>&, vector<int>&);

void hueristicGreedy(vector<int>& s1, vector<int>& s2){
    int first = MAXW.second.first;
    s1.push_back(first);
    int second = MAXW.second.second;
    s2.push_back(second);
    for(int i = 0; i < N; i++){
        if(i != first && i != second){
            int val1 = sigmaValue(i, s1);
            int val2 = sigmaValue(i, s2);
            if(val1 > val2){
                s2.push_back(i);
            }
            else{
                s1.push_back(i);
            }
        }
    }
}

int calculateMui(vector<int>& s1, vector<int>& s2, vector<int>& s3, vector<pair<int,int>>& mapping){
    vector<int>::iterator it3 = s3.begin();
    int v1 = sigmaValue(*it3, s1);
    int v2 = sigmaValue(*it3, s2);
    int minw = min(v1,v2);
    int maxw = max(v1,v2);
    mapping.push_back(make_pair(*it3, max(v1, v2)));
    it3++;
    while(it3 != s3.end()){
        int v1 = sigmaValue(*it3, s1);
        int v2 = sigmaValue(*it3, s2);
        mapping.push_back(make_pair(*it3, max(v1, v2)));
        minw = min(minw, min(v1,v2));
        maxw = max(maxw, max(v1,v2));
        it3++;
    }
    double val = minw + alpha*(maxw - minw);
    return val;
}

void hueristicSemiGreedy(vector<int>& s1, vector<int>& s2){
    vector<int> s3(nodes);
    vector<pair<int,int>> mapping;
    for(int i = 0; i < N; i++){
        int mui = calculateMui(s1, s2, s3, mapping);
        vector<int> rcl;
        vector<pair<int,int>>::iterator it3 = mapping.begin();
        while(it3 != mapping.end()){
            pair<int,int> val = *it3;
            if(val.second >= mui) rcl.push_back(val.first);
            it3++;
        }
        int random = rand() % rcl.size();
        int node = rcl[random];
        int v1 = sigmaValue(node, s1);
        int v2 = sigmaValue(node, s2);

        if(v1 > v2){
            s2.push_back(node);
        }
        else{
            s1.push_back(node);
        }
        for(auto it = s3.begin(); it != s3.end(); it++){
            if(*it == node){
                s3.erase(it);
                break;
            }
        }
        rcl.clear();
        mapping.clear();
    }
}

void randomFunction(){
    vector<int> s1, s2;
    for(int i = 0; i < N; i++){
        int val = rand()% 2;
        if(val == 0){
            s1.push_back(i);
        }
        else{
            s2.push_back(i);
        }
    }
    int cut = calculateCut(s1, s2);
    random_cut = cut;
    std::cout << "max cut for random: " << cut << endl;
}


int sigmaValue(int n, vector<int>& s){
    int sum = 0;
    vector<int>::iterator it = s.begin();
    while(it != s.end()){
        sum += graph[*it][n];
        it++;
    }
    return sum;
}

int localSearch(vector<int> &s1, vector<int> &s2){
    bool change = true;
    int count =  0;
    while(change){
        count++;
        change = false;
        vector<int>::iterator it1 = s1.begin();
        while(it1 != s1.end()){
            int v1 = sigmaValue(*it1, s1);
            int v2 = sigmaValue(*it1, s2);
            if(v1 > v2){
                int value = *it1;
                s1.erase(it1);
                s2.push_back(value);
                change = true;
                break;
            }
            it1++;
        }
        if(change){
            continue;
        }
        vector<int>::iterator it2 = s2.begin();
        while(it2 != s2.end()){
            int v1 = sigmaValue(*it2, s2);
            int v2 = sigmaValue(*it2, s1);
            if(v1 > v2){
                int value = *it2;
                s2.erase(it2);
                s1.push_back(value);
                change = true;
                break;
            }
            it2++;
        }
    }
    return count;
}

int calculateCut(vector<int>& s1, vector<int>& s2){
    int val = 0;
    vector<int>::iterator it1 = s1.begin();
    while(it1 != s1.end()){
        vector<int>::iterator it2 = s2.begin();
        while(it2 != s2.end()){
            if(graph[*it1][*it2] != 0)
                val += graph[*it1][*it2];
            it2++;
        }
        it1++;
    }
    return val;
}

void localSearch1(){
    std::cout << "inside local search 1" << endl;
    vector<int> X;
    vector<int> Y;
    hueristicGreedy(X, Y);
    int cut = calculateCut(X, Y);
    greedy_cut = cut;
    std::cout << "max cut for greedy: " << cut << endl;
    int count = localSearch(X, Y);
    int val2 = calculateCut(X, Y);
    local_best_val = val2;
    local_itr = count;
    std::cout << "max cut for local search 1: " << val2 << endl;
    std::cout << "total itaration count for local serach: " << count <<  endl;
}

void grasp(int maxIteration){
    vector<int> X;
    vector<int> Y;
    hueristicSemiGreedy(X, Y);
    localSearch(X, Y);
    int val1 = calculateCut(X, Y);
    semi_greedy_cut = val1;
    std::cout << "max cut for semi-greedy: " << val1 << endl;
    std::cout << "inside grasp" << endl;
    for(int  i = 1; i < maxIteration; i++){
        vector<int> s1;
        vector<int> s2;
        hueristicSemiGreedy(s1, s2);
        localSearch(s1, s2);
        int val2 = calculateCut(s1, s2);
        if(val2 > val1){
            X = s1;
            Y = s2;
            val1 = val2;
        }
    }
    grasp_best_val = val1;
    grasp_itr = maxIteration;
    std::cout << "max cut " << val1 << endl;
    std::cout << "in X " << X.size() << " in Y " << Y.size() <<endl;
    std::cout << "Itearation count : " << maxIteration << endl;
}

int main(){
    ofstream output("output.csv");
    output << "Name, |v| or n, |E| or m, Simple Randomized or Randomized-1, Simple greedy or Greedy-1, Semi-greddy-1, Local-1(No of iteration), Local-1(Best Value), Grasp(no of iteration), Grasp(Best value)" << endl;   
    for(int i = 0; i < 30; i++){
        int n,m;
        string name = "set1/g" + to_string(i+1) + ".rud";
        ifstream in(name);

        pair<int, pair<int,int>> maxW;
        in >> n >> m;
        N = n;
        M = m;
        std::cout << "n: " << n  << " m: " << m <<endl; 
        graph.resize(n);
        nodes.resize(n);
        for(int i = 0; i < n; i++){
            graph[i].resize(n);
            nodes[i] = i;
        }
        int v1,v2,w;
        in >> v1 >> v2 >> w;
        maxW.first = w;
        maxW.second = make_pair(v1-1,v2-1);
        graph[v1-1][v2-1] = w;
        graph[v2-1][v1-1] = w;
        while (in >> v1 >> v2 >> w) {
            graph[v1-1][v2-1] = w;
            graph[v2-1][v1-1] = w;
            if(w > maxW.first){
                maxW.first = w;
                maxW.second = make_pair(v1-1,v2-1);
            }
        }

        MAXW.first = maxW.first;
        MAXW.second = maxW.second;
        grasp(20);
        localSearch1();
        randomFunction();
        std::cout << "\n";
        output << name << ", " << n << ", " << m << ", " << random_cut << ", " << greedy_cut << ", " << semi_greedy_cut << ", " << local_itr << ", " << local_best_val << ", " << grasp_itr << ", " << grasp_best_val << endl;
        grasp(40);
        localSearch1();
        randomFunction();
        std::cout << "\n";
        output << name << ", " << n << ", " << m << ", " << random_cut << ", " << greedy_cut << ", " << semi_greedy_cut << ", " << local_itr << ", " << local_best_val << ", " << grasp_itr << ", " << grasp_best_val << endl;
        for(int i = 0; i < n; i++){
            graph[i].clear();
        }
        graph.clear();
    }
    return 0;
}