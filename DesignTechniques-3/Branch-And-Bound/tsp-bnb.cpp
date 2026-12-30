#include <iostream>
#include <vector>
#include <queue>

using namespace std;
using Graph = vector<vector<int>>;

const int INF = 1e9;

struct Node{
    vector<vector<int>> reducedMatrix;
    vector<int> path;
    int cost;   // Lower bound (c_hat)
    int vertex; // Current city
    int level;  // Number of edges in path so far
};

// Compare cost
struct compareCost{
    bool operator()(const Node& a, const Node& b){
        return a.cost > b.cost;
    }
};

// Reduces the matrix in-place and returns the reduction cost
int reduceMatrix(vector<vector<int>>& mat, int n){
    int reductionCost = 0;

    // Row reduction
    for(int i = 0; i < n; i++){
        int rowMin = INF;
        for(int j = 0; j < n; j++){
            if(mat[i][j] < rowMin) rowMin = mat[i][j];
        }
        if(rowMin != INF && rowMin > 0){
            reductionCost += rowMin;
            for(int j = 0; j < n; j++){
                if(mat[i][j] != INF) mat[i][j] -= rowMin;
            }
        }
    }

    // Column reduction
    for(int j = 0; j < n; j++){
        int colMin = INF;
        for(int i = 0; i < n; i++){
            if(mat[i][j] < colMin) colMin = mat[i][j];
        }
        if(colMin != INF && colMin > 0){
            reductionCost += colMin;
            for(int i = 0; i < n; i++){
                if(mat[i][j] != INF) mat[i][j] -= colMin;
            }
        }
    }

    return reductionCost;
}

void solveTSP(const Graph& costMatrix){
    int n = costMatrix.size();
    priority_queue<Node, vector<Node>, compareCost> pq;

    // Initialize root node at city 0
    Node root;
    root.reducedMatrix = costMatrix;
    root.path = {0};
    root.vertex = 0;
    root.level = 0;
    root.cost = reduceMatrix(root.reducedMatrix, n);

    pq.push(root);

    while(!pq.empty()){
        Node curr = pq.top();
        pq.pop();

        int u = curr.vertex;

        // If all cities are visited, the first leaf popped is optimal
        if(curr.level == n - 1){
            curr.path.push_back(0); // Return to start
            cout << "Minimum Cost: " << curr.cost << "\nOptimal Path: ";
            for(int i = 0; i < curr.path.size(); i++){
                cout << curr.path[i] << (i + 1 < curr.path.size() ? " -> " : "\n");
            }
            return;
        }

        // Branch to all unvisited cities
        for(int v = 0; v < n; v++){
            if(curr.reducedMatrix[u][v] != INF){
                Node child;
                child.reducedMatrix = curr.reducedMatrix;
                child.path = curr.path;
                child.path.push_back(v);
                child.vertex = v;
                child.level = curr.level + 1;

                // Invalidate row u and column v
                for(int k = 0; k < n; k++){
                    child.reducedMatrix[u][k] = INF;
                    child.reducedMatrix[k][v] = INF;
                }

                // Prevent premature return to city 0
                if(child.level < n - 1){
                    child.reducedMatrix[v][0] = INF;
                }

                int redCost = reduceMatrix(child.reducedMatrix, n);
                child.cost = curr.cost + curr.reducedMatrix[u][v] + redCost;

                pq.push(child);
            }
        }
    }

    cout << "No Hamiltonian cycle exists.\n";
}

int main(){
    Graph costMatrix ={
        {INF, 20,  30,  10,  11},
        {15,  INF, 16,  4,   2},
        {3,   5,   INF, 2,   4},
        {19,  6,   18,  INF, 3},
        {16,  4,   7,   16,  INF}
    };

    solveTSP(costMatrix);
    return 0;
}