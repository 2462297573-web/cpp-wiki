#include <iostream>
#include<cstdlib>
#include<ctime>
using namespace std;

int dieRoll1(){
    
    int roll1 = rand() % 6 + 1;
    cout<<"roll1: "<<roll1<<endl;
    return roll1;
}
int dieRoll2(){
    
    int roll2 = rand() % 6 + 1;
    cout<<"roll2: "<<roll2<<endl;
    return roll2;
}
int main(){
    srand(time(0));
    int input,sum;
    cout<<"if you want to start the game please enter 1"<<endl;
    cin>>input;
    if(input==1){
        int die1 = dieRoll1();
        int die2 = dieRoll2();
        sum = die1 + die2;
        cout<<"Rolling the dice for the first time..."<<endl;
        cout<<"The first die is: "<<die1<<endl;
        cout<<"The second die is: "<<die2<<endl;
        cout<<"The sum of the two dice is: "<<sum<<endl;
    }
    else{
        cout<<"Game not started."<<endl;
        return 0;
    }
    if(sum==7 || sum==11){
        cout<<"You win!"<<endl;
        cout<<"you have rolled the dice for 1 time"<<endl;
        return 0;
    }
    else if(sum==2 || sum==3 || sum==12){
        cout<<"You lose!"<<endl;
        cout<<"you have rolled the dice for 1 time"<<endl;
        return 0;
    }
    else{
        cout<<"The game continues..."<<endl;
    }
    int times=1,sum2,die_1,die_2;
    for(int i=2;;i++){
        sum2=0;
        die_1 = dieRoll1();
        die_2 = dieRoll2();
        sum2 = die_1 + die_2;
        cout<<"Rolling the dice for the "<<i<<" time..."<<endl;
        cout<<"The first die is: "<<die_1<<endl;
        cout<<"The second die is: "<<die_2<<endl;
        cout<<"The sum of the two dice is: "<<sum2<<endl;
        times++;
        if(sum2==sum){
            cout<<"You win!"<<endl;
            break;
        }
        else if(sum2==7){
            cout<<"You lose!"<<endl;
            break;
        }
        else{
            cout<<"The game continues..."<<endl;
        }
    }
    cout<<"you have rolled the dice for "<<times<<" times"<<endl;
    cout<<"Game over."<<endl;

    return 0;

}