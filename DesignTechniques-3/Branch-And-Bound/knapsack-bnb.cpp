#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;
const int INF = 1e9;

struct Item{
    int id;      // Original 1-based index
    int profit;
    int weight;
};

struct Node{
    int level;          // Index of last item decided (0 at root)
    int weight;         // Total weight included so far
    int profit;         // Total negated profit included so far
    double c;           // Cost (with fractions allowed)
    int u;              // Upper bound (without fractions)
    vector<int> x;      // Binary decision vector (0 or 1)
};

// Comparator for Min-Heap ordered by node.c (most negative cost at top)
struct CompareCost{
    bool operator()(const Node& a, const Node& b) const{
        return a.c > b.c;
    }
};

// Comparator for profit/ weight ratio
bool compareRatio(const Item& a, const Item& b){
    return (double)a.profit / a.weight > (double)b.profit / b.weight; 
}

void printResult(vector<int>& final_x, int upper, int total_weight, int M){
    int n = final_x.size();

    cout << "Maximum Profit: " << -upper << "\n";
    cout << "Total Weight:   " << total_weight << " / " << M << "\n";
    cout << "Solution Vector (x1..xn): (";
    for (int i = 0; i < n; i++) {
        cout << final_x[i] << (i + 1 < n ? ", " : "");
    }
    cout << ")\n";
}

// Calculate fractional cost (c) and non-fractional upper bound (u)
void calculateBounds(Node& node, int n, int M, const vector<Item>& items){
    int w = node.weight;
    double c = node.profit;
    int u = node.profit;

    // items is 0-indexed, so the next undecided item is at index node.level
    for(int i = node.level; i < n; i++){
        if(w + items[i].weight <= M){
            w += items[i].weight;
            u -= items[i].profit;
            c -= items[i].profit;
        }else{
            int remaining = M - w;
            c -= ((double)items[i].profit / items[i].weight) * remaining;
            break;
        }
    }

    node.c = c;
    node.u = u;
}

void knapsack_bnb(int n, int M, vector<Item> items) {
    // 1. Sort items in descending order of profit/weight ratio
    sort(items.begin(), items.end(), compareRatio);

    int upper = INF;
    vector<int> res(n, 0);
    priority_queue<Node, vector<Node>, CompareCost> pq;

    // 2. Initialize Root & Global Upper Bound
    Node root = {0, 0, 0, 0.0, 0, {}};
    calculateBounds(root, n, M, items);
    upper = root.u;
    pq.push(root);

    // 3. Explore Live Nodes
    while (!pq.empty()) {
        Node curr = pq.top();
        pq.pop();

        // Prune: if smallest cost in heap exceeds upper, stop early
        if (curr.c > upper) {
            break;
        }

        // Leaf node reached
        if (curr.level == n) {
            if (curr.profit <= upper) {
                upper = curr.profit;
                res = curr.x;
            }
            continue;
        }

        int k = curr.level; // Next item index (0-based)

        // Branch 1: Include item k i.e 1
        if (curr.weight + items[k].weight <= M) {
            Node left;
            left.level = curr.level + 1;
            left.weight = curr.weight + items[k].weight;
            left.profit = curr.profit - items[k].profit;
            left.x = curr.x;
            left.x.push_back(1);

            calculateBounds(left, n, M, items);
            if (left.u < upper) {
                upper = left.u;
            }
            if (left.c <= upper) {
                pq.push(left);
            }
        }

        // Branch 2: Exclude item k i.e 0
        Node right;
        right.level = curr.level + 1;
        right.weight = curr.weight;
        right.profit = curr.profit;
        right.x = curr.x;
        right.x.push_back(0);

        calculateBounds(right, n, M, items);
        if (right.u < upper) {
            upper = right.u;
        }
        if (right.c <= upper) {
            pq.push(right);
        }
    }

    // Map decisions back to original item order
    vector<int> final_x(n, 0);
    int total_weight = 0;
    for (int i = 0; i < n; i++) {
        if (res[i] == 1) {
            final_x[items[i].id - 1] = 1;
            total_weight += items[i].weight;
        }
    }

    // 4. Print Result
    printResult(final_x, upper, total_weight, M);
}

int main() {
    int M = 15;
    vector<Item> items = {
        {1, 10, 2},
        {2, 10, 4},
        {3, 12, 6},
        {4, 18, 9}
    };

    knapsack_bnb(items.size(), M, items);
    return 0;
}