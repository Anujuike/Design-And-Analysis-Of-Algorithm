#pragma once
#include <vector>
#include <numeric>
#include <utility>

class DSU {
    std::vector<int> parent, rnk, size;
    int components;

public:
    explicit DSU(int n) : parent(n), rnk(n, 0), size(n, 1), components(n) {
        std::iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    bool unite(int x, int y) {
        int rootx = find(x);
        int rooty = find(y);
        if (rootx == rooty) return false;

        if (rnk[rootx] < rnk[rooty]) std::swap(rootx, rooty);  // rootx has the higher (or equal) rank

        parent[rooty] = rootx;
        size[rootx] += size[rooty];
        if (rnk[rootx] == rnk[rooty]) rnk[rootx]++;
        --components;
        return true;
    }

    bool same(int x, int y){ 
		return find(x) == find(y); 
	}

    int getsize(int x){ 
		return size[find(x)];
	}
	
    int getrank(int x){
		return rnk[find(x)];
	}

    int count() const{
		return components;
	}
};