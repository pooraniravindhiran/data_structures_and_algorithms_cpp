// TC- O(logn)
// SC- O(1)

class Solution {
public:
    int minOperations(int n) {
        // at every step, we need to add or subtract
        // if there is a set bit, then we need to subtract
        // but when there are consecutive set bits, instead of subtracting those many times, we can add once and subtract one eg 7- 3 times if subtract, 2 times if add+subtract

        int ans = 0;
        while(n>0){
            // remove trailing zeros
            if(n%2==0)
                n /= 2;

            // case 1: 1 needs to be subtracted- (if n == 11 or n's last 2 digits are 01)
            else if(n==3 or ((n&3)==1)){
                n--;
                ans++;
            }

            // case 2: 1 needs to be added (if last 2 digits are 11)
            else{
                n++;
                ans++;
            }
        }
        return ans;
    }
};
