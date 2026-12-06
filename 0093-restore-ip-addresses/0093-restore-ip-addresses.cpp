class Solution {
private:

    void backtrack(string& s, int i){
        if(path.size()==4){
            if(i==s.size()){
                string ip = path[0]+"."+path[1]+"."+path[2]+"."+path[3];
                ips.push_back(ip);
            }
            return;
        }

        for(int len=1; len<=3; len++){
            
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
            backtrack(s, i+len);

            // undo
            path.pop_back();

        }
    }

public:

    vector<string> ips;
    vector<string> path;
    vector<string> restoreIpAddresses(string s) {
        int n = s.size();
        if(n>12)
            return {};

        backtrack(s, 0);
        return ips;
    }
};