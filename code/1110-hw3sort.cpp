#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

void generateArray(int arr[], int n);
void bubbleSort(int arr[], int n);
void selectSort(int arr[], int n);
void insertSort(int arr[], int n);
void printArray(int arr[], int n);

void swap(int &a, int &b);

int main(){
    double start, end;
    int numberArray[10];
    int n = 10;
    generateArray(numberArray, n);
    cout << "排序前:";
    printArray(numberArray, n);
    start = clock();
    bubbleSort(numberArray, n);
    end = clock();
    cout << "冒泡排序:" << (end - start) / CLOCKS_PER_SEC << "秒" << endl << endl;

    cout << "排序前:";
    generateArray(numberArray, n);
    printArray(numberArray, n);
    start = clock();
    insertSort(numberArray, n);
    end = clock();
    cout << "插入排序:" << (end - start) / CLOCKS_PER_SEC << "秒" << endl << endl;

    cout << "排序前:";
    generateArray(numberArray, n);
    printArray(numberArray, n);
    start = clock();
    selectSort(numberArray, n);
    end = clock();
    cout << "选择排序:" << (end - start) / CLOCKS_PER_SEC << "秒" << endl << endl;

    return 0;
}
void generateArray(int arr[], int n){
    static int seed = 0;              
    if (seed == 0) { seed = (int)time(NULL); srand(seed); }
    for (int i = 0; i < n; i++){
        arr[i] = rand() % 100 + 1;
    }
}
void printArray(int arr[], int n){
    for (int i = 0; i < n; i++){
        cout << arr[i] << " ";
    }
    cout << endl;
}
void swap(int &a, int &b){
    int temp = a;
    a = b;
    b = temp;
}
void bubbleSort(int arr[], int n){
    for (int i = 0; i < n - 1; i++){
        for (int j = 0; j < n - i - 1; j++){
            if (arr[j] > arr[j + 1]){
                swap(arr[j], arr[j + 1]);
            }
        }
        cout << "第" << i + 1 << "趟:";
        printArray(arr, n);
    }
}
void insertSort(int arr[], int n){
    for (int i = 1; i < n; i++){
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key){
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
        cout << "第" << i << "趟:";
        printArray(arr, n);
    }
}
void selectSort(int arr[], int n){
    for (int i = 0; i < n - 1; i++){
        int minIndex = i;
        for (int j = i + 1; j < n; j++){
            if (arr[j] < arr[minIndex]){
                minIndex = j;
            }
        }
        if (minIndex != i){
            swap(arr[i], arr[minIndex]);
        }
        
        cout << "第" << i + 1 << "趟:";
        printArray(arr, n);
    }
}