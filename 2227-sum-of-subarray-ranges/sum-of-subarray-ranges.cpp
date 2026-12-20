class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        stack<int> minst;
        stack<int> maxst;
        long long minsum = 0;
        long long maxsum = 0;
        int size = nums.size();
        for(int i=0; i<size; i++){

            while(!minst.empty() && nums[minst.top()] >= nums[i]){
                int index = minst.top();
                minst.pop();

                int l = (minst.empty()) ? -1 : minst.top();
                long long contribution = (1LL * nums[index] * (i - index) * (index - l));
                minsum += contribution;
            }
            minst.push(i);

            while(!maxst.empty() && nums[maxst.top()] <= nums[i]){
                int index = maxst.top();
                maxst.pop();

                int l = (maxst.empty()) ? -1 : maxst.top();
                long long contribution = (1LL * nums[index] * (i - index) * (index - l));
                maxsum += contribution;
            }
            maxst.push(i);
        }

        while(!minst.empty()){
            int index = minst.top();
            minst.pop();
            int l = (minst.empty()) ? -1 : minst.top();
            long long contribution = (1LL * nums[index] * (size - index) * (index - l));
            minsum += contribution;
        }

        while(!maxst.empty()){
            int index = maxst.top();
            maxst.pop();
            int l = (maxst.empty()) ? -1 : maxst.top();
            long long contribution = (1LL * nums[index] * (size - index) * (index - l));
            maxsum += contribution;
        }
        return maxsum - minsum;
    }
};
