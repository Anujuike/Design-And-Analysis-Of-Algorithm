#include<iostream>
#include<string>

using namespace std;

int naiveStringMatching(const string& T, const string& P){
	int n = T.size();
	int m = P.size();
	int j;

	for(int i = 0; i <= n-m; i++){
		j = 0;
		while(j < m && T[i + j] == P[j]) j++;
		if(j == m) return i;
	}
	return -1;
}

int main(){
	string T, P;
	
	// Taking input
	cout << "Enter text: ";
	cin >> T;

	cout << "Enter pattern: ";
	cin >> P;

	int pos = naiveStringMatching(T, P);

	if(pos == -1){
		cout << "Match Not Found\n";
		return 1;
	}
	
	cout << "Match found at starting position: " << pos+1 << "\n";
	return 0;
}
