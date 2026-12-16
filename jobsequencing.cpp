#include<iostream>
#include<vector>
#include<string>
#include<algorithm>

using namespace std;

struct jobs{
	string id;
	int profit;
	int deadline;
};

bool cmp(const jobs &a, const jobs &b){
	return a.profit > b.profit;
}

int jobsequencing(vector<jobs>& job, vector<string>& slot){
	sort(job.begin(), job.end(), cmp);
	
	int maxdeadline = 0;
	for(auto j: job){
		maxdeadline = max(maxdeadline, j.deadline);
	}

	slot.assign(maxdeadline+1, "");
	int totalprofit = 0;

	for(auto j: job){
		for(int t = j.deadline; t >= 1; t--){
			if(slot[t].empty()){
				slot[t] = j.id;
				totalprofit += j.profit;
				break;
			}
		}
	}

	return totalprofit;

}

int main(){
	int n;
	cout << "Enter number of jobs: ";
	cin >> n;

	//taking job input
	vector<jobs> job(n);
	for(int i = 0; i < n; i++){
		cout << "job " << i+1 <<":";
		cin >> job[i].id >> job[i].profit >> job[i].deadline;
	}
	
	//finding optimal job sequence
	vector<string> slot;
	int totalprofit = jobsequencing(job, slot);

	cout << "Job sequence: ";
	for(int i = 1; i < slot.size(); i++){
		cout << slot[i] << " ";
	}
	cout << "\n TotalProfit: " << totalprofit << "\n";

	return 0;
}
