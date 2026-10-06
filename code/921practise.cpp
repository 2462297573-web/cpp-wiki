#include<iostream>
#include<vector>
using namespace std;

int main(){
    vector<int> scores;
    
    int n;
    double sum=0;
    double maxScore;
    double minScore;
    cout<<"how many numbers do you want to enter?" <<endl;
    cin>>n;

    for(int i =0;i<n;i ++){
        cout <<"please enter the number" <<endl;
        double temp;
        cin>> temp;
        sum = sum + temp;
        scores.push_back(temp);
        if(i ==0){
            maxScore = temp;
            minScore = temp;
        }
         
        if(scores[i] > maxScore){
            maxScore = scores[i];
        }
        if(scores[i] < minScore){
            minScore = scores[i];
        }
        
    }
    for(int i =0;i< scores.size();i++){
        cout << scores[i] << " ";
    }
    cout << endl;
    cout << "Sum: " << sum << endl;
    cout << "Maximum Score: " << maxScore << endl;
    cout << "Minimum Score: " << minScore << endl;
    cout<<"the average of the scores is: " << sum/scores.size() <<endl;

    return 0;
}