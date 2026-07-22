class Solution {
public:
    int majorityElement(vector<int>& nums) {
        sort(nums.begin(), nums.end());

        int major = (nums.size() / 2) + 1;

        int curr, result;

        for (int i = 0; i < nums.size(); i++) {
            if (!i || nums[i] != nums[i - 1]) {
                curr = 1;
                result = nums[i];
            }
            else {
                curr++;
            }

            if (curr == major) {break;}
        }

        return result;
    }
};
