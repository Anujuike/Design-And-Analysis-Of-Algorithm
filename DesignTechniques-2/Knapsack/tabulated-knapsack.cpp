#include<iostream>
#include<vector>

using namespace std;
vector<vector<int>> dp; //global cache table

struct Items{
	int value;
	int weight;
};

int knapsack(const vector<Items>& item, int w, int n){
	//initilizing dp
	for(int i = 0; i < n+1; i++){
		for(int j = 0; j < w+1; j++){
			if(i == 0 || j == 0){
				dp[i][j] = 0;
			}
		}
	}

	//solving knapsack
	for(int i = 1; i < n+1; i++){
		for(int j = 1; j < w+1; j++){
			int wt = item[i-1].weight;
			int val = item[i-1].value;

			if(wt <= j){
				dp[i][j] = max(val + dp[i-1][j-wt], dp[i-1][j]);
			}
			else{
				dp[i][j] = dp[i-1][j];
			}
		}
	}

	return dp[n][w];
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
