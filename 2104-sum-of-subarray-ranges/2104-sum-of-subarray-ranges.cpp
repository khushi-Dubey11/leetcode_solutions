class Solution {
    long long sumOfExtrema(const vector<int>& nums, bool findMax) {
        int n = nums.size();
        vector<int> left(n), right(n), st;

        // Previous greater-or-equal for max; previous less-or-equal for min.
        for (int i = 0; i < n; ++i) {
            while (!st.empty() &&
                   (findMax ? nums[st.back()] < nums[i]
                            : nums[st.back()] > nums[i])) {
                st.pop_back();
            }

            left[i] = st.empty() ? i + 1 : i - st.back();
            st.push_back(i);
        }

        st.clear();

        // Next strictly greater for max; next strictly smaller for min.
        for (int i = n - 1; i >= 0; --i) {
            while (!st.empty() &&
                   (findMax ? nums[st.back()] <= nums[i]
                            : nums[st.back()] >= nums[i])) {
                st.pop_back();
            }

            right[i] = st.empty() ? n - i : st.back() - i;
            st.push_back(i);
        }

        long long sum = 0;
        for (int i = 0; i < n; ++i) {
            sum += 1LL * nums[i] * left[i] * right[i];
        }
        return sum;
    }

public:
    long long subArrayRanges(vector<int>& nums) {
        return sumOfExtrema(nums, true) - sumOfExtrema(nums, false);
    }
};