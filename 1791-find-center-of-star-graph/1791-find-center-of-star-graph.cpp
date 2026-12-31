class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        unordered_map<int, int> mp;

        for(vector<int> edge : edges){
            mp[edge[0]]++;
            mp[edge[1]]++;
        }

        for(pair<int, int> nodes : mp){
            int node = nodes.first;
            int nodeDegree = nodes.second;

            if(nodeDegree == edges.size()){
                return node;
            }
        }

        return -1;
    }
};