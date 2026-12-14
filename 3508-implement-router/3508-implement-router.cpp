// SC- O(n)

class Router {
private:
    int limit;
    queue<vector<int>> q;
    set<vector<int>> present;
    unordered_map<int, deque<int>> samedest_q;
public:
    Router(int memoryLimit) {
        // TC- O(1)
        this->limit = memoryLimit;
    }
    
    bool addPacket(int source, int destination, int timestamp) {
        // TC- O(logn)
        vector<int> packet = {source, destination, timestamp};

        if(present.find(packet)!=present.end())
            return false;
        
        if(present.size()==limit)
            forwardPacket();

        present.insert(packet);
        q.push(packet);
        samedest_q[destination].push_back(timestamp);
        return true;
    }
    
    vector<int> forwardPacket() {
        // TC- O(logn)
        if(q.size()==0)
            return {};

        vector<int> oldest = q.front();
        q.pop();
        present.erase(oldest);
        samedest_q[oldest[1]].pop_front();
        return oldest;
    }
    
    int getCount(int destination, int startTime, int endTime) {
        // TC- O(log k)
        if(samedest_q.find(destination)==samedest_q.end())
            return 0;

        deque<int>& curr = samedest_q[destination];
        if(curr.size()==0)
            return 0;
        
        int left = 0; int right = curr.size()-1;
        while(left<right){
            int mid = left+(right-left)/2;

            if(curr[mid]<startTime)
                left = mid+1;
            else
                right = mid;
        }
        int lb = (curr[left]>=startTime) ? left:-1;
        if(lb==-1)
            return 0;

        left = 0;
        right = curr.size()-1;
        while(left<right){
            int mid = left+(right-left+1)/2;

            if(curr[mid]>endTime)
                right = mid-1;
            else
                left = mid;
        }
        int ub = (curr[left]<=endTime) ? left:-1;
        if(ub==-1)
            return 0;

        if(lb>ub)
            return 0;
            
        return ub-lb+1;
    }
};

/**
 * Your Router object will be instantiated and called as such:
 * Router* obj = new Router(memoryLimit);
 * bool param_1 = obj->addPacket(source,destination,timestamp);
 * vector<int> param_2 = obj->forwardPacket();
 * int param_3 = obj->getCount(destination,startTime,endTime);
 */