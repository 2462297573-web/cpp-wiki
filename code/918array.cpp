#include<iostream>
using namespace std;

int main(){
    double sum = 0;
    int scores[5];
    int maxscore;
    int minscore;
    cout<<"please enter 5 scores"<<endl;
    for(int i=0;i<5;i++){
        cin>>scores[i];
        if (i==0){
            maxscore = scores[i];
            minscore = scores[i];
        }
        if (scores[i]>maxscore){
            maxscore = scores[i];

        }
        if (scores[i]<minscore){
            minscore = scores[i];
        }
    }
    cout <<"the scores you entered are "<<endl;

    for(int i=0;i<5;i++){
        cout<<scores[i]<<" ";
        sum = sum + scores[i];
    }   
    
    cout<<endl;
    cout <<"the average of the score is "<<sum/5.0 <<endl;
    cout <<"the maximum score is "<<maxscore <<endl;
    cout <<"the minimum score is "<<minscore <<endl;
    return 0;
    

}