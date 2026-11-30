class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        deque<int> dq;  // 只存下标
        vector<int> res;
        for (int i=0; i<nums.size(); i++) {
            // 清除队尾比当前值小的
            while(!dq.empty() && nums[dq.back()] <= nums[i]) {
                dq.pop_back();
            }
            dq.push_back(i);

            // 清除队首太老的（超出滑动窗口的）
            while(dq.front() <= i-k) {
                dq.pop_front();
            }

            // 窗口形成后，队列第一个就是当前窗口最大的
            if (i >= k-1) {
                res.push_back(nums[dq.front()]);
            }
        }
        return res;
    }
};
