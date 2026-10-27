#include <iostream>
using namespace std;
int main(){
    int day;
    cout<<"please input the day of the week(1-7):";
    cin>>day;

    switch(day){
        case 1:
        cout<<"it is Monday"<<endl;
        break;

        case 2:
        cout<<"it is Tuesday"<<endl;
        break;

        case 3:
        cout<<"it is Wednesday"<<endl;
        break;

        case 4:
        cout<<"it is Thursday"<<endl;
        break;

        case 5:
        cout<<"it is Friday"<<endl;
        break;

        case 6:
        cout<<"it is Saturday"<<endl;
        break;

        case 7:
        cout<<"it is Sunday"<<endl;
        break;

        default:
        cout<<"please input the right day of the week(1-7)"<<endl;
    }
    return 0;
}