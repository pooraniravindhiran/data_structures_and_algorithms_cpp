// SC- O(p)

class FirstUnique {
private:
    queue<int> q;
    unordered_map<int, int> freq;
public:
    FirstUnique(vector<int>& nums) {
        // TC- O(n)
        for(auto& num:nums){
            q.push(num);
            freq[num]++;
        }
    }
    
    int showFirstUnique() {
        // TC- O(1) amortized
        while(!q.empty() and freq[q.front()]>1)
            q.pop();
        
        if(q.empty())
            return -1;
        
        return q.front();
    }
    
    void add(int value) {
        // TC- O(1)
        q.push(value);
        freq[value]++;
    }
};

/**
 * Your FirstUnique object will be instantiated and called as such:
 * FirstUnique* obj = new FirstUnique(nums);
 * int param_1 = obj->showFirstUnique();
 * obj->add(value);
 */