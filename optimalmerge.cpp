#include<iostream>
#include<vector>
#include<queue>

using namespace std;

int optimalMerge(vector<int>& cost){
	int totalcost = 0, a, b, c;
	priority_queue<int, vector<int>, greater<int>> minheap(cost.begin(), cost.end());

	while(minheap.size() > 1){
		//extracting 2 samllest cost
		a = minheap.top();
		minheap.pop();
		b = minheap.top();
		minheap.pop();

		//calculating totalcost and inserting back
		c = a + b;
		totalcost += c;
		minheap.push(c);
	}
	return totalcost;
}

int main(){
	vector<int> cost;
	int i, totalcost;
	//input cost of file
	while(cin >> i)
		cost.push_back(i);

	//calculating totalcost
	totalcost = optimalMerge(cost);

	cout << "\nTotal cost to merge files: " << totalcost << "\n";

	return 0;
}
