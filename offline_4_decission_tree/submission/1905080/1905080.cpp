#include<bits/stdc++.h>
using namespace std;

vector<int> attributes(6);

vector<set<string>> attr_values;
vector<vector<string>> allData;

class Node{
    public:
    int attr;
    string decission;
    vector<pair<string, Node*>> attr_val;
    Node(){
        attr = -2;
        decission = "";
    }
};

double formula(double prob){
    double value = 0;
    value = prob*log2(prob);
    return -1*value;
}

double get_entropy(vector<int>& helper, int sum){
    double entropy = 0;
    if(sum == 0){
        return 0;
    }
    for(int i = 0; i < 4; i++){
        double prob = double(helper[i])/sum;
        if(prob != 0){
            entropy += formula(prob);
        }
    }
    return entropy;
}

double helper_remainder(vector<int> &training_set){
    int sum = training_set.size();
    vector<int> helper(4,0);
    double counts = 0;
    vector<int>::iterator itr = training_set.begin();
    while(itr != training_set.end()){
        if(allData[6][*itr] == "unacc"){
            helper[0] = helper[0] + 1;
        }
        else if(allData[6][*itr] == "acc"){
            helper[1] = helper[1] + 1;
        }
        else if(allData[6][*itr] == "good"){
            helper[2] = helper[2] + 1;
        }
        else if(allData[6][*itr] == "vgood"){
            helper[3] = helper[3] + 1;
        }
        itr++;
    }
    counts = get_entropy(helper, sum);
    return counts;
}

double get_ramainder(int attr, vector<int> &training_set){
    double remain = 0;
    int attr_size = attr_values[attr].size();
    vector<vector<int>> all_subset;
    for(int i = 0; i < attr_size; i++){
        vector<int> sets;
        all_subset.push_back(sets);
    }
    vector<int>::iterator it1 = training_set.begin();
    while(it1 != training_set.end()){
        set<string>::iterator it2 = attr_values[attr].begin();
        int count = 0;
        while(it2 != attr_values[attr].end()){
            if(allData[attr][*it1] == *it2){
                all_subset[count].push_back(*it1);
                break;
            }
            it2++;
            count++;
        }
        it1++;
    }
    for(int i = 0; i < attr_size; i++){
        double counts = 0;
        counts = helper_remainder(all_subset[i]);
        remain += counts * double(all_subset[i].size());
    }
    return remain/double(training_set.size());
}


void generate_training_set(vector<int>& training_set, int attr, string value, vector<int>& new_training_set){
    vector<int>::iterator it1 = training_set.begin();
    while(it1 != training_set.end()){
        if(allData[attr][*it1] == value){
            new_training_set.push_back(*it1);
        }
        it1++;
    }
}

string take_decission(vector<int>& training_set){
    int a,b,c,d;
    a = b = c = d = 0;
    vector<int>::iterator itr = training_set.begin();
    while(itr != training_set.end()){
        if(allData[6][*itr] == "unacc"){
            a++;
        }
        else if(allData[6][*itr] == "acc"){
            b++;
        }
        else if(allData[6][*itr] == "good"){
            c++;
        }
        else if(allData[6][*itr] == "vgood"){
            d++;
        }
        itr++;
    }
    int max_val = max(a,b);
    max_val = max(max_val,c);
    max_val = max(max_val,d);
    if(a == max_val){
        return "unacc";
    }
    else if(b == max_val){
        return "acc";
    }
    else if(c == max_val){
        return "good";
    }
    else{
        return "vgood";
    }
}

void make_decission_tree(vector<int>& training_set, int left_attr, Node* root){
    if(left_attr == 0){
        root->attr = -1;
        root->decission = take_decission(training_set);
        return;
    }

    double counts = helper_remainder(training_set);
    
    if(counts == 0){
        root->attr = -1;
        root->decission = take_decission(training_set);
        return;
    }

    double max_entropy = 2;
    int taken_attr = -1;
    for(int i = 0; i < 6; i++){
        if(attributes[i] != 1){
            double min_entropy = get_ramainder(i, training_set);
            if(min_entropy < max_entropy){
                max_entropy = min_entropy;
                taken_attr = i;
            }
        }
    }
    attributes[taken_attr] = 1;
    root->attr = taken_attr;
    set<string> attr_vals = attr_values[taken_attr];
    set<string>::iterator it2 = attr_vals.begin();
    int i = 0;
    while(it2 != attr_vals.end()){
        Node* node = new Node();
        vector<int> new_training_set;
        generate_training_set(training_set, taken_attr, *it2, new_training_set);
        make_decission_tree(new_training_set, left_attr - 1, node);
        root->attr_val.push_back(make_pair(*it2, node));
        i++;
        it2++;
    }
    attributes[taken_attr] = 0;
}

void print_tree(Node* root, int n){
    if(root->attr == -1){
        for(int i = 0; i < n; i++){
            cout << "\t";
        }
        cout << "leaf: " << root->decission <<  endl;
        return;
    }
    vector<pair<string, Node*>>::iterator itr = root->attr_val.begin();
    while(itr != root->attr_val.end()){
        for(int i = 0; i < n; i ++){
            cout << "\t";
        }
        cout << "chosen attr: " << root->attr << " " << "chosen value: " << (*itr).first << endl;
        print_tree((*itr).second, n+1);
        itr++;
    }
}

bool get_result(int data, Node* root, string result){
    bool val;
    if(root->attr == -1){
        if(result == root->decission){
            return true;
        }
        return false;
    }
    vector<pair<string, Node*>>::iterator itr = root->attr_val.begin();
    while(itr != root->attr_val.end()){
        if(allData[root->attr][data] == (*itr).first){
            val = get_result(data, (*itr).second, result);
        }
        itr++;
    }
    return val;
}

double get_accuracy(vector<int>& test_set, Node* root){
    double accuraacy = 0;
    vector<int>::iterator itr = test_set.begin();
    int total = test_set.size();
    int count = 0;
    while(itr != test_set.end()){
        bool val = get_result(*itr, root, allData[6][*itr]);
        if(val){
            count++;
        }
        itr++;
    }
    accuraacy = (double(count) / total) * 100.0;
    return accuraacy;
}

double stanard_deviation(vector<double>& accuracy, double avg){
    double var = 0;
    vector<double>::iterator itr = accuracy.begin();
    while(itr != accuracy.end()){
        var += pow(*itr - avg, 2);
        itr++;
    }
    var = var/accuracy.size();
    return var;
}

int main(){
    string file = "car.data";
    ifstream in(file);

    string line;

    for(int i = 0; i < 7; i++){
        vector<string> newVect;
        set<string> newSet;
        allData.push_back(newVect);
        attr_values.push_back(newSet);
    }

    while(getline(in, line)){
        stringstream ss(line);
        string token;
        int i = 0;
        while (getline(ss, token, ',')) {
            allData[i].push_back(token);
            if(!attr_values[i].count(token)){
                attr_values[i].insert(token);
            }
            i++;
        }
    }

    int total = allData[0].size();

    std::cout << total << "\n";
    double avg = 0;
    vector<double> accuracies;
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<> dis(0, 1);
    for(int i = 0; i < 20; i++){
        int training_set_count = total*(80.0/100);

        vector<int> training_set;
        vector<int> test_set;

        int count = 0;
        for (int i = 0; i < total; i++) {
            if (dis(gen) < 0.8) {
                training_set.push_back(i);
                count++;
            }
            else{
                test_set.push_back(i);
            }
            if (count == training_set_count) {
                count = i;
                break;
            }
        }
        for(int i = count + 1; i < total; i++){
            test_set.push_back(i);
        }

        // std::cout << training_set.size() << endl;
        // std::cout << test_set.size() << endl;

        Node* root = new Node();
        make_decission_tree(training_set, 6, root);
        // print_tree(root, 0);
        double accuracy = get_accuracy(test_set, root);
        accuracies.push_back(accuracy);
        avg += accuracy;
        cout << "accuracy: "  << accuracy << endl;
    }
    avg = avg / 20.0;
    cout << "avg: " << avg << endl;
    double var = stanard_deviation(accuracies, avg);
    cout << "standard deviation: " << var << endl;
    cout << "ended succesfully" << endl;
    return 0;
}