class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        vector<int> pos(1000001, -1);

        // Store the initial positions
        for(int i = 0; i < nums.size(); i++) {
            pos[nums[i]] = i;
        }

        // Apply operations
        for(auto &op : operations) {
            int a = op[0];
            int b = op[1];

            int idx = pos[a];

            nums[idx] = b;

            pos[b] = idx;
            pos[a] = -1;
        }

        return nums;
    }
};