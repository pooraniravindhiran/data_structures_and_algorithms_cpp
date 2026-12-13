// TC- O(n)
// SC- O(n)

class Solution {
private:
    int evaluate(string& s, int& i){
        stack<int> st;
        char op = '+';
        int num = 0;
        while(i<=s.size()){
            char ch = (i==s.size()) ? '+':s[i];

            if(isdigit(ch)){
                num = num*10 + (ch-'0');
                i++;
            }

            else if(ch=='('){
                i++;
                num = evaluate(s, i);
            }
            
            else{
                if(op=='+')
                    st.push(num);
                
                else if(op=='-')
                    st.push(-1*num);
                
                else if(op=='*'){
                    int prev = st.top();
                    st.pop();
                    st.push(prev*num);
                }

                else if(op=='/'){
                    int prev = st.top();
                    st.pop();
                    st.push(prev/num);
                }

                i++;
                
                if (ch == ')') break;  // apply first, then return

                num = 0;
                op = ch;
            }
        }

        int ans = 0;
        while(!st.empty()){
            ans += st.top();
            st.pop();
        }
        return ans;
    }
public:
    int calculate(string s) {
        int i =0;
        return evaluate(s, i);
    }
};