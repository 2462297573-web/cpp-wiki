//预期输入3，输出A>B,A>B，A>C,B>C<B>C
#include<iostream>
using namespace std;

void hanoi(int n, char from, char to, char via) {
    if (n == 1) {
        cout << from << " -> " << to << endl;
        return;
    }
    hanoi(n - 1, from, via, to);
    cout << from << " -> " << to << endl;
    hanoi(n - 1, via, to, from);
}

int main(){
    int plate;
    char from,to,via;
    cout<<"how many plates?"<<endl;
    cin>>plate;
    cout<<"where do we start to move the plates?"<<endl;
    cin>>from;
    cout<<"where do the plates go through as a transition?"<<endl;
    cin>>via;
    cout<<"where should the plates be moved to?"<<endl;
    cin>>to;
    hanoi(plate,from,to,via);

    return 0;


}