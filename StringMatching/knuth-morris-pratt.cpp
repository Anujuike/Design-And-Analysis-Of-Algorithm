#include<iostream>
#include<string>
#include<vector>

using namespace std;

void computeLps(vector<int>& lps, const string& P){
	int m = P.size();
	lps.assign(m, 0);
	int len = 0, i = 1;

	while(i < m){
		if(P[i] == P[len]){
			len++;
			lps[i] = len;
			i++;
		}
		else{
			if(len > 0){
				len = lps[len-1];
			}
			else{
				lps[i] = 0;
				i++;
			}
		}
	}

}

int kmp(const string& T, const string& P){
	vector<int> lps;
	int n = T.size();
	int m = P.size();

	//finding lps for pattern
	computeLps(lps, P);
	
	// text and pattern pointers
	int i = 0, j = 0;

	while(i < n){
		if(T[i] == P[j]){
			i++;
			j++;
			if(j == m){
				return i - m; // pattern found
			}
		}
		else{
			if(j > 0) j = lps[j-1];
			else i++;
		}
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

	int pos = kmp(T, P);

	if(pos == -1){
		cout << "Match Not Found\n";
		return 1;
	}
	
	cout << "Match found at starting position: " << pos+1 << "\n";
	return 0;
}
