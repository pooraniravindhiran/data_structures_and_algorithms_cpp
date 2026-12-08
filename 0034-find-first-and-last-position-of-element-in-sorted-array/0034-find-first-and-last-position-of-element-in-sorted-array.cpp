// TC- O(logn)
// SC- O(1)

class Solution {
public:
    vector<int> searchRange(vector<int>& nums, int target) {
        int lb = -1;
        int left =0;
        int right = nums.size()-1;
        while(left<=right){
            int mid = left+(right-left)/2;
            if(nums[mid]>=target){
                if(nums[mid]==target)
                    lb = mid;
                right = mid-1;
            }
            else
                left = mid+1;
        }

        int ub = -1;
        left =0;
        right = nums.size()-1;
        while(left<=right){
            int mid = left+(right-left)/2;
            if(nums[mid]>target)
                right = mid-1;
            else{
                if(nums[mid]==target)
                    ub = mid;
                left = mid+1;
            }
        }

        return {lb, ub};
    }
};