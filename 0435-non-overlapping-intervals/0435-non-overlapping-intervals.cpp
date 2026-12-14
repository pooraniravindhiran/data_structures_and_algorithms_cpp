// TC- O(nlogn)
// SC- O(n)

class Solution {
public:
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        // min intervals to be removed
        // max intervals to be retained- sort by end times- pick whichever ends earlier if overlap is there
        
        sort(intervals.begin(), intervals.end(), [](vector<int>& a, vector<int>& b){return a[1]<b[1];});
        int end = intervals[0][1];
        int ans = 0;

        for(int i=1; i<intervals.size(); i++){
            if(intervals[i][0]<end)
                ans++;
            else
                end = intervals[i][1];
        }
        return ans;
    }
};

// 1,11     2,12     11,22    1,100