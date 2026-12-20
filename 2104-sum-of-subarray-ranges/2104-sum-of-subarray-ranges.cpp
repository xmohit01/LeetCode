class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();

        stack<int> s;
        vector<int> prevMin(n, -1);
        vector<int> nextMin(n, n);
        vector<int> prevMax(n, -1);
        vector<int> nextMax(n, n);

        for(int i = 0; i < n; i++){ // First left smaller
            while(!s.empty() && nums[s.top()] >= nums[i]) s.pop();
            if(!s.empty()) prevMin[i] = s.top();
            s.push(i);
        }

        s = stack<int>();
        for(int i = n - 1; i >= 0; i--){ // First right smaller
            while(!s.empty() && nums[s.top()] > nums[i]) s.pop();
            if(!s.empty()) nextMin[i] = s.top();
            s.push(i);
        }

        s = stack<int>();
        for(int i = 0; i < n; i++){ // First left greater
            while(!s.empty() && nums[s.top()] <= nums[i]) s.pop();
            if(!s.empty()) prevMax[i] = s.top();
            s.push(i);
        }

        s = stack<int>();
        for(int i = n - 1; i >= 0; i--){ // First right greater
            while(!s.empty() && nums[s.top()] < nums[i]) s.pop();
            if(!s.empty()) nextMax[i] = s.top();
            s.push(i);
        }

        long long totalSum = 0;

        for(int i = 0; i < n; i++){
            long long leftMinCount = i - prevMin[i];
            long long rightMinCount = nextMin[i] - i;
            long long totalMinSubarrays = leftMinCount * rightMinCount;

            long long leftMaxCount = i - prevMax[i];
            long long rightMaxCount = nextMax[i] - i;
            long long totalMaxSubarrays = leftMaxCount * rightMaxCount;

            totalSum += (totalMaxSubarrays * nums[i]) - (totalMinSubarrays * nums[i]);
        }

        return totalSum;
    }
};