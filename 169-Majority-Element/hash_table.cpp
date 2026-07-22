class Solution {
public:
    int majorityElement(vector<int>& nums) {
        int i;
        unordered_map<int, int> r;
        int major = (nums.size() / 2) + 1;

        for (i = 0; i < nums.size(); i++) {
            if ((++r[nums[i]]) == major) {break;}
        }

        return nums[i];
    }
};
