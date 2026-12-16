#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

//item structure
struct item{
	float profit;
	float weight;
};

bool cmp(struct item& a, struct item& b){
	return (a.profit / a.weight) > (b.profit / b.weight);
}

float knapsack(vector<item>& items, float w){
	sort(items.begin(), items.end(), cmp);
	float remaining = w;
	float totalprofit = 0;

	for(auto i: items){
		if(i.weight <= remaining){
			remaining -= i.weight;
			totalprofit += i.profit;
		}
		else{
			totalprofit += i.profit * (remaining / i.weight);
			break;
		}
	}
	return totalprofit;
}

int main(){
	int n;
	cout << "Enter number of items: ";
	cin >> n;

	//taking items
	vector<item> items(n);
	for(int i = 0; i < n; i++){
		cout << "Enter item " << i + 1 << " : ";
		cin >> items[i].profit >> items[i].weight;
	}

	float w;
	cout << "Enter Knapsack capacity: ";
	cin >> w;
	
	float totalprofit = knapsack(items, w);

	cout << "Totalprofit: " << totalprofit << "\n";

	return 0;
}
