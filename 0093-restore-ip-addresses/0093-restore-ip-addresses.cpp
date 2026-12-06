// TC- O(1)
// SC- O(1)

class Solution {
private:
    void backtrack(string& s, int i, vector<string>& path){
        // when to stop? - if 4 segments are reached
        if(path.size()==4){
            if(i==s.size()){
                string ip = path[0]+"."+path[1]+"."+path[2]+"."+path[3];
                ips.push_back(ip);
            }
            return;
        }

        // what are my choices?- at every place, i can take 1,2, or 3 digits
        for(int len=1; len<=3; len++){
            
            // when is a choice invalid? - when len is not within s.size or when value is not valid or when there are leading 0s
            if(i+len>s.size())
                break;
            string segment = s.substr(i, len);
            if(len > 1 && segment[0] == '0')
                break;
            if(stoi(segment)>255)
                break;

            // choose
            path.push_back(segment);

            // explore
            backtrack(s, i+len, path);

            // undo
            path.pop_back();
        }
    }

public:

    vector<string> ips;
    vector<string> restoreIpAddresses(string s) {
        int n = s.size();
        if(n>12)
            return {};

        vector<string> path;
        backtrack(s, 0, path);
        return ips;
    }
};