// TC- O(log(min(m, n)))
// SC- O(1)

class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        int m = nums1.size();
        int n = nums2.size();

        if(m>n){
            swap(nums1, nums2);
            swap(m, n);
        }
        
        int half_len = (m+n+1)/2;
        int left = 0;
        int right = m;

        while(left<=right){
            int mid1 = left+(right-left)/2;
            int mid2 = half_len-mid1;

            // if Aleft>Bright - move mid1 to left
            if(mid1>0 and mid2<n and nums1[mid1-1]>nums2[mid2])
                right = mid1-1;

            // if Aright<Bleft - move mid1 to right
            else if(mid2>0 and mid1<m and nums1[mid1]<nums2[mid2-1])
                left = mid1+1;

            else{
                // found cut
                // max left
                int max_left;
                if(mid1==0)
                    max_left = nums2[mid2-1];
                else if(mid2==0)
                    max_left = nums1[mid1-1];
                else
                    max_left = max(nums1[mid1-1], nums2[mid2-1]);

                if((m+n)%2!=0)
                    return max_left;

                // min right
                int min_right;
                if(mid1==m)
                    min_right = nums2[mid2];
                else if(mid2==n)
                    min_right = nums1[mid1];
                else
                    min_right = min(nums1[mid1], nums2[mid2]);

                return ((double)max_left+min_right)/2.0;
            }
        }
        return 0.0;
    }
};