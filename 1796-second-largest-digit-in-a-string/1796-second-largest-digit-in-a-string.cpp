class Solution {
public:
    int secondHighest(string s) {
        vector<int> arr(10, 0);

        for(int i = 0; i < s.size(); i++){
            char ch = s[i];
            if(isdigit(ch)){
                arr[ch-'0']++;
            }
        }

        int k = 1;

        for(int i = arr.size()-1; i >= 0; i--){
            if(arr[i] > 0){
                if(k == 0) return i;
                k--;
            }
        }

        return -1;
    }
};