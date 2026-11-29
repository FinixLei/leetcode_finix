class Solution {
private:
    pair<int, int> findMaxValue(vector<int>& nums, int left, int right) {
        int count = 0;
        int currMax = INT_MIN;
        for (int i=left; i<=right; i++) {
            if (nums[i] == currMax) {
                count ++;
            }
            else if (nums[i] > currMax) {
                currMax = nums[i];
                count = 1;
            }
        }
        return make_pair(currMax, count);
    }
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        pair<int, int> pi = findMaxValue(nums, 0, k-1);
        int currMax = pi.first;
        int count = pi.second;
        vector<int> res = {currMax};

        for (int i=k; i<nums.size(); i++) {
            int delValue = nums[i-k];
            int newValue = nums[i];
            
            if (newValue > currMax) {
                res.push_back(newValue);
                currMax = newValue;
                count = 1;
            }
            else if (newValue == currMax) {
                res.push_back(currMax);

                if (delValue == currMax) {
                    // do not change count and currMax
                }
                else {  // delValue != currMax, so delValue < currMax
                    count += 1;  // only increase count by 1, as newValue is equal to currMax
                }
            }
            else {  // newValue < currMax, so go to check if delValue == currMax and if count == 1
                if (delValue == currMax) {
                    count -= 1;
                    if (count > 0) {  // still use currMax
                        res.push_back(currMax);
                    }
                    else { // count <= 0, need to update currMax
                        pair<int, int> tmp = findMaxValue(nums, i-k+1, i);
                        currMax = tmp.first;
                        count = tmp.second;
                        res.push_back(currMax);
                    }
                }
                else {  // delValue != currMax, so delValue < currMax, so still use currMax
                    res.push_back(currMax);
                }
            }
        }
        return res;
    }
};
