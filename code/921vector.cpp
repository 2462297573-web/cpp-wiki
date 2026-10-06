#include <iostream>
#include <vector>

using namespace std;

int main(){

    vector<int> scores;

    int n;
    cout << "how many scores do you want to enter? ";
    cin >> n;

    cout<<"Enter the scores: ";
    for(int i =0;i< n;i ++){
        int temp;
        cin >> temp;
        scores.push_back(temp);
    }
    cout << "youve entered " << scores.size() << " scores" << endl;

    for(int i =0;i< scores.size();i++){
        cout << scores[i] << " ";
    }
    cout << endl;

    return 0;
}