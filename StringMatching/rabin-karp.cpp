#include<iostream>
#include<vector>
#include<string>

// typedef
using namespace std;
using uchar = unsigned char;
using ll = long long;

// global variable
const ll base = 256;
const ll q = 1e9 + 7; // large prime

vector<int> rabinKarp(const string& T, const string& P){
	int n = T.size();
	int m = P.size();
	
	// feasibility check
	if(m == 0 || m > n) return {};

	vector<int> res;
	ll h = 1;
	ll t = 0, p = 0;
	
	// initial hash calculation
	for(int i = 0; i < m; i++){
		p = (p * base + (uchar)P[i]) % q;
		t = (t * base + (uchar)T[i]) % q;
		if(i) h = h * base % q;
	}

	for(int i = 0; i <= n-m; i++){
		if(p == t && T.compare(i, m, P) == 0) res.push_back(i+1);
		if(i < n-m){
			t = ((t - (uchar)T[i] * h % q) * base + (uchar)T[i+m]) % q;
			if(t < 0) t += q;
		}

	}
	return res;
}

int main(){
	string T, P;
	cout << "Enter text: ";
	getline(cin, T);
	cout << "Enter pattern: ";
	getline(cin, P);
	
	vector<int> res;
	res = rabinKarp(T, P);

	if(res.empty()){
		cout << "Match Not Found\n";
		return 1;
	}

	cout << "Match Found At Starting Position/'s: ";
	for(int i: res) cout << i << " ";
	cout << "\n";

	return 0;
}
