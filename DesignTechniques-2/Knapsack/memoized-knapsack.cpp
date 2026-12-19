#include<iostream>
#include<vector>

using namespace std;
vector<vector<int>> dp; //global cache table

struct Items{
	int value;
	int weight;
};

int knapsack(const vector<Items>& item, int w, int n){
	//base case
	if(n==0 || w==0) return 0;

	//cache lookup;
	if(dp[n][w] != -1) return dp[n][w];
	
	int wt = item[n-1].weight;
	int val = item[n-1].value;

	if(wt <= w){
		return dp[n][w] = max(val + knapsack(item, w - wt, n-1), knapsack(item, w, n-1));
	}
	else{
		return dp[n][w] = knapsack(item, w, n-1);
	}
}

int main(){
	int n, w;
	//taking item input
	cout << "Enter number of items: ";
	cin >> n;
	
	vector<Items> item(n);
	for(int i = 0; i < n; i++){
		cout << "Enter item " << i+1 << ":";
		cin >> item[i].value >> item[i].weight;
	}

	cout << "Enter knapsack weight: ";
	cin >> w;

	//global cache table initialization
	dp.assign(n+1, vector<int>(w+1, -1));

	//finding maxprofit;
	int maxProfit = knapsack(item,w,n);
	cout << "Maximum Profit: " << maxProfit << "\n";

	return 0;
}
