
class Solution {
public:
    int longestSubarray(vector<int>& nums) {

        int n = nums.size();

        vector<int> left(n, 1);
        vector<int> right(n, 1);

        // Longest non-decreasing subarray ending at i
        for(int i = 1; i < n; i++) {

            if(nums[i] >= nums[i-1]) {
                left[i] = left[i-1] + 1;
            }
        }

        // Longest non-decreasing subarray starting at i
        for(int i = n-2; i >= 0; i--) {

            if(nums[i] <= nums[i+1]) {
                right[i] = right[i+1] + 1;
            }
        }

        int ans = *max_element(left.begin(), left.end());

        // Try replacing every index i
        for(int i = 0; i < n; i++) {

            int L = (i > 0) ? left[i-1] : 0;
            int R = (i < n-1) ? right[i+1] : 0;

            if(i > 0 && i < n-1 &&
               nums[i-1] > nums[i+1]) {

                ans = max(ans, max(L+1, R+1));

            }
            else {

                ans = max(ans, L+1+R);
            }
        }

        return ans;
    }
};
