#include<iostream>
#include<vector>
using namespace std;

void merge(vector<int>& arr, int low, int mid, int high){
    vector<int> left(arr.begin() + low, arr.begin() + mid + 1);
    vector<int> right(arr.begin() + mid + 1, arr.begin() + high + 1);

    int i, j, k;
    i = j = 0;
    k = low;
    while(i < left.size() && j < right.size()){
        if(left[i] <= right[j]){
            arr[k] = left[i++];
        }
        else{
            arr[k] = right[j++];
        }
        k++;   
    }
    while(i < left.size()){
        arr[k++] = left[i++];
    }
    while(j < right.size()){
        arr[k++] = right[j++];
    }
}

void mergesort(vector<int>& arr, int low, int high){
    if(low >= high) return; //base case
    int mid;
    mid = (high + low) / 2;
    mergesort(arr, low, mid);
    mergesort(arr, mid + 1, high);
    merge(arr, low, mid, high);
}

int main(){
    vector<int> arr;
    int x;
    cout << "Enter numbers: ";
    //taking input
    while(cin >> x)
        arr.push_back(x);
    cout << "\n";

    if(!arr.empty()){
    mergesort(arr, 0, arr.size() - 1);
    }
    else{
        cout << "No numbers entered." << endl;
        return 0;
    }
    //printing output
    cout << "Sorted list: ";
    for(int i: arr)
        cout << i << " ";
    cout << " \n";
    return 0;
}