#include<iostream>
#include<vector>

using namespace std;
using Matrix = vector<vector<int>>;

bool isValid(int row, int col, Matrix& board, int n){
	//checking row
	for(int c = 0; c < col; c++){
		if(board[row][c])
			return false;
	}
	//checking diagonal
	int i = row, j = col;
	while(i > 0 && j >0){
		if(board[i-1][j-1])
			return false;
		
		i--;
		j--;
	}
	//checking off-diagonal
	i = row, j = col;
	while(i < n-1 && j > 0){
		if(board[i+1][j-1])
			return false;
		i++;
		j--;
	}

	return true;
}

void nQueen(int col, Matrix& board, vector<int>& temp, Matrix& config, int n){
	if(col == n){
		config.push_back(temp);
		return;
	}
	for(int row = 0; row < n; row++){
		if(!isValid(row, col, board, n)) //control
			continue;
		
		//choose
		board[row][col] = 1;
		temp.push_back(row);

		//recursive call
		nQueen(col+1, board, temp, config, n);

		//undo
		temp.pop_back();
		board[row][col] = 0;
	}
}

int main(){
	int n;
	cout << "Enter board size: ";
	cin >> n;
	
	//initializing board
	Matrix board(n, vector<int>(n, 0));

	//actual resultant vector
	Matrix config;

	//pseudo resultant vector
	vector<int> temp;
	
	//first function call
	nQueen(0, board, temp, config, n);
	
	cout << "Total solutions: " << config.size() << "\n";
	for(const auto& sol : config){
		for(int row : sol)
			cout << row + 1 << " ";
		cout << "\n";
	}

	return 0;
}
