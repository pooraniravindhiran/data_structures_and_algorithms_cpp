// TC- O(1)
// SC- O(1)

class Solution {
public:
    bool isValidSudoku(vector<vector<char>>& board) {
        vector<bool> visited (10, false);
        for(auto& row:board){
            for(int i=0; i<row.size(); i++){
                if(row[i]=='.')
                    continue;
                if(visited[row[i]-'0']){
                    // cout<<"yes";
                    return false;
                }
                visited[row[i]-'0'] = true;
            }
            visited.assign(10, false);
        }

        for(int j=0; j<board[0].size(); j++){
            for(int i=0; i<board.size(); i++){
                if(board[i][j]=='.')
                    continue;
                if(visited[board[i][j]-'0'])
                    return false;
                visited[board[i][j]-'0'] = true;
            }
            visited.assign(10, false);
        }

        for(int i=0; i<9; i++){
            int sr = (i/3)*3; // 0,1,2 have 0; 3,4,5 have 3; 6,7,8 have 6
            int sc = (i%3)*3; // 0,3,6 have 0; 1,4,7 have 3;
            for(int j=0; j<9; j++){
                int a = sr+ (j/3); // 0,0,0,1,1,1,
                int b = sc+ (j%3); // 0,1,2
                if(board[a][b]=='.')
                    continue;
                if(visited[board[a][b]-'0'])
                    return false;
                visited[board[a][b]-'0'] = true;
            }
            visited.assign(10, false);
        }
        return true;
    }
};