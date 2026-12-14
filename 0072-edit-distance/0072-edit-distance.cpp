// TC- O(mn)
// SC- O(mn)

class Solution {
public:
    int minDistance(string word1, string word2) {
        int m = word1.size();
        int n = word2.size();

        vector<vector<int>> dp(m+1, vector<int> (n+1, 0)); // dp[i][j] denotes min num of operations to convert first i chars of word1 to first j chars of word2

        // base cases
        for(int i=0; i<=m; i++) // second word is empty, so need to delete
            dp[i][0] = i;
        for(int j=0; j<=n; j++) // first word is empty, so need to add
            dp[0][j] = j;

        for(int i=1; i<=m; i++){
            for(int j=1; j<=n; j++){

                if(word1[i-1]==word2[j-1]){
                    dp[i][j] = dp[i-1][j-1];
                }
                else{
                    int insert = dp[i][j-1];
                    int del = dp[i-1][j];
                    int replace = dp[i-1][j-1];
                    dp[i][j] = 1+min({insert, del, replace});
                }
            }
        } 
        return dp[m][n];
    }
};