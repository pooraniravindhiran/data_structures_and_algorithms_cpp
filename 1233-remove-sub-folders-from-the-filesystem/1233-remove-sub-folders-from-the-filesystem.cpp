// TC- O(nlogn+nL)
// SC- O(nL)

class Solution {
public:
    vector<string> removeSubfolders(vector<string>& folder) {
        sort(folder.begin(), folder.end());

        vector<string> filtered;

        for(int i=0; i<folder.size(); i++){
            if(filtered.empty()){
                filtered.push_back(folder[i]);
                continue;
            }

            string& last = filtered.back();
            if(folder[i].substr(0, last.size())==last and folder[i].size()>last.size() and folder[i][last.size()]=='/')
                continue;
            filtered.push_back(folder[i]);
        }
        return filtered;
    }
};