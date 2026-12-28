// TC- O(mn*4*(3^(l-1)))
// SC- O(l) where l is the length of the word

class Solution {
private:
    vector<int> dirs = {-1, 0, 1, 0, -1};
    bool helper(vector<vector<char>>& board, string word, int i, int r, int c){
        // if word idx > word len, found word
        int w = word.size();
        if(i==w)
            return true;

        int m = board.size();
        int n = board[0].size();

        // Mark as visited
        char original = board[r][c];
        board[r][c] = '#';

        // four choices- try one if it works, explore, undo
        for(int d=0; d<dirs.size()-1; d++){
            int next_r = r+dirs[d];
            int next_c = c+dirs[d+1];
            if(next_r>=0 and next_r<m and next_c>=0 and next_c<n and board[next_r][next_c]==word[i]){
                if(helper(board, word, i+1, next_r, next_c))
                    return true;
            }
        }

        board[r][c] = original;
        return false;
    }
public:
    bool exist(vector<vector<char>>& board, string word) {
        int m = board.size();
        int n = board[0].size();
        
        for(int i=0; i<m; i++){
            for(int j=0; j<n;j++){
                if(board[i][j]==word[0]){
                    if(helper(board, word, 1, i, j))
                        return true;
                }
            }
        }
        return false;
    }
};