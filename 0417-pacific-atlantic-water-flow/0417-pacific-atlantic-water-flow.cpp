// TC- O(mn)
// SC- O(mn)

class Solution {
private:
    vector<int> dirs = {-1, 0, 1, 0, -1};
    void dfs(int r, int c, vector<vector<bool>>& visited, vector<vector<int>>& heights){

        int m = heights.size();
        int n = heights[0].size();

        // mark as visited
        visited[r][c] = true;

        // check for 4 unvisited neighbors within grid and which are accesible
        for(int d=0; d<dirs.size()-1; d++){
            int next_r = r+dirs[d];
            int next_c = c+dirs[d+1];

            if(next_r>=0 and next_c>=0 and next_r<m and next_c<n and visited[next_r][next_c]==false and heights[next_r][next_c]>=heights[r][c])
                dfs(next_r, next_c, visited, heights);
        }
    }
public:
    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        vector<vector<int>> ans;

        int m = heights.size();
        int n = heights[0].size();
        vector<vector<bool>> pacific(m, vector<bool> (n, false));
        vector<vector<bool>> atlantic(m, vector<bool> (n, false));

        // find cells that are accessible from pacific
        for(int i=0; i<n; i++)
            dfs(0, i, pacific, heights);
        for(int i=1; i<m; i++)
            dfs(i, 0, pacific, heights);

        // find cells that are accessible from atlantic
        for(int i=0; i<n; i++)
            dfs(m-1, i, atlantic, heights);
        for(int i=0; i<m-1; i++)
            dfs(i, n-1, atlantic, heights);

        // if present in both atlantic and pacific, add to ans
        for(int i=0; i<m; i++){
            for(int j=0; j<n; j++){
                if(pacific[i][j] and atlantic[i][j])
                    ans.push_back({i, j});
            }
        }

        return ans;
    }
};