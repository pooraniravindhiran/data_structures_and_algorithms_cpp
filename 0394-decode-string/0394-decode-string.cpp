// TC- O(n)
// SC- O(n)

class Solution {
public:
    string decodeString(string s) {
        int i = 0;
        int n = s.size();
        stack<pair<int, string>> st;
        int num=0;
        string curr="";

        for(int i=0; i<s.size(); i++){
            char ch = s[i];

            if(isdigit(ch))
                num = (num*10)+(ch-'0');
            
            else if(ch=='['){
                st.push({num, curr});
                curr = "";
                num = 0;
            }

            else if(ch==']'){
                pair<int, string> top = st.top();
                st.pop();
                int count = top.first;
                string prev = top.second;

                for(int j=0; j<count; j++)
                    prev += curr;
                
                curr = prev;
            }

            else
                curr += ch;
        }
        return curr;
    }
};