class Solution {
    // Standard Disjoint Set Union (DSU) with Path Compression and Union by Rank
    struct DSU {
        vector<int> parent, rank;
        DSU(int n) : parent(n), rank(n, 0) {
            iota(parent.begin(), parent.end(), 0);
        }
        
        int find(int x) {
            if (parent[x] != x) {
                parent[x] = find(parent[x]);
            }
            return parent[x];
        }
        
        void unite(int x, int y) {
            int rootX = find(x);
            int rootY = find(y);
            if (rootX != rootY) {
                if (rank[rootX] < rank[rootY]) swap(rootX, rootY);
                parent[rootY] = rootX;
                if (rank[rootX] == rank[rootY]) rank[rootX]++;
            }
        }
    };

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.length();
        DSU dsu(n);
        
        // 1. Connect all swappable indices
        for (const auto& p : pairs) {
            dsu.unite(p[0], p[1]);
        }
        
        // 2. Group indices by their connected component root
        // Using a vector of vectors instead of unordered_map avoids hashing overhead
        vector<vector<int>> components(n);
        for (int i = 0; i < n; ++i) {
            components[dsu.find(i)].push_back(i);
        }
        
        // 3. Sort characters within each component and place them back
        for (const auto& indices : components) {
            if (indices.size() <= 1) continue; // Optimization: single chars don't move
            
            string chars = "";
            chars.reserve(indices.size());
            for (int idx : indices) {
                chars.push_back(s[idx]);
            }
            
            sort(chars.begin(), chars.end());
            
            for (int i = 0; i < indices.size(); ++i) {
                s[indices[i]] = chars[i];
            }
        }
        
        return s;
    }
};