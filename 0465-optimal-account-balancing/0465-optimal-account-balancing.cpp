// TC- O(t+p!) where t is number of transactions
// SC- O(p) where p is number of people with nz net balance

class Solution {
private:
    unordered_map<int, int> net;
    vector<int> bal;
    int helper(int i){
        // this function tells the minimum number of transactions required to settle the debt given it is settled upto i

        int n = bal.size();

        // if nb is 0 already, then skip it
        while(i<n and bal[i]==0) 
            i++;

        // there are no more transactions required after n
        if(i==n)
            return 0;
        
        int best = INT_MAX;
        // for all available choices starting from next idx
        for(int j=i+1; j<n; j++){
            // skip if that choice is 0 or same sign- why?
            if((bal[j]>0 and bal[i]<0) or (bal[j]<0 and bal[i]>0)){
                // choose it
                bal[j] += bal[i];

                // explore
                best = min(best, 1+helper(i+1));

                // undo
                bal[j] -= bal[i];

                // pruning
                if(bal[i]+bal[j]==0)
                    break;
            }
        }

        return best;
    }
public:
    int minTransfers(vector<vector<int>>& transactions) {
        // history of transactions don't matter, you need to know net balance to understand who is finally owed and who owes, so compute that
        for(auto& transaction: transactions){
            net[transaction[0]] += transaction[2];
            net[transaction[1]] -= transaction[2];
        }

        // // now + nb means they will get money, -nb means they owe money, 0 means nothing. so push only non-zero net balances into a vector
        bal.clear();
        for (auto& [person, v] : net)
            if (v != 0) bal.push_back(v);

        // if you have positive or negative nb, you try to find the next person with opposite sign so you can make a transaction and transfer ur b to them, then undo the transaction to see if there's a better person to do it with
        return helper(0);
    }
};