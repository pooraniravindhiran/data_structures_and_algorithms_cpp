class Solution {
public:
    int max_profit = INT_MIN;
    int jobScheduling(vector<int>& startTime, vector<int>& endTime, vector<int>& profit) {
        int n = startTime.size();

        vector<vector<int>> jobs;
        for(int i=0; i<n; i++)
            jobs.push_back({endTime[i], startTime[i], profit[i]});

        sort(jobs.begin(), jobs.end());
        vector<int> dp(n + 1, 0);
        vector<int> ends;
        for(int i = 0; i < n; i++)
            ends.push_back(jobs[i][0]);

        for(int i=1; i<=n; i++){
            int skip = dp[i-1];

            int previous = upper_bound(
                ends.begin(), ends.begin() + i - 1, jobs[i-1][1]
            ) - ends.begin();

            int take = jobs[i-1][2] + dp[previous];
            dp[i] = max(skip, take);
        }
        return dp[n];
    }
};