class Solution {
public:
    int majorityElement(vector<int>& nums) {
        return searchMajority(nums, 0, nums.size() - 1);
    }

private:
    int searchMajority(vector<int>& nums, int start, int end) {
        if (start == end) {return nums[start];}

        int middle = (start + end) / 2;
        int major = (end - start + 1) / 2;

        int left = searchMajority(nums, start, middle);

        if (left != INT_MAX) {
            int count = 0;

            for (int i = start; i <= end; i++) {
                if (left == nums[i]) {
                    count++;

                    if (count > major) {return left;}
                }
            }
        }

        int right = searchMajority(nums, middle + 1, end);

        if (right != INT_MAX) {
            int count = 0;

            for (int i = start; i <= end; i++) {
                if (right == nums[i]) {
                    count++;

                    if (count > major) {return right;}
                }
            }
        }

        return INT_MAX;
    }
};
