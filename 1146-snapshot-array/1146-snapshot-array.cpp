// SC- O(l*s)

class SnapshotArray {
private:
    vector<vector<vector<int>>> ds;
    int snap_id;
public:
    SnapshotArray(int length) {
        // TC- O(l)
        snap_id = 0;
        ds.assign(length, vector<vector<int>> {});
        for(int i=0; i<length; i++)
            ds[i].push_back({snap_id, 0});
    }
    
    void set(int index, int val) {
        // TC- O(1)
        auto& curr = ds[index].back();

        int curr_snapid = curr[0];
        int curr_val = curr[1];

        if(curr_snapid==snap_id)
            ds[index].back()[1] = val;
        else
            ds[index].push_back({snap_id, val});
    }
    
    int snap() {
        // TC- O(1)
        return snap_id++;
    }
    
    int get(int index, int snap_id) {
        // TC- O(log s)
        auto& curr = ds[index];
        int left = 0;
        int right = curr.size()-1;
        while(left<=right){
            int mid = left+(right-left)/2;
            if(curr[mid][0]==snap_id)
                return curr[mid][1];
            else if(curr[mid][0]<snap_id)
                left = mid+1;
            else
                right = mid-1;
        }

        // what if req snap is isnt there? then u return largest id that is smaller than given- so right.
        // left stores smallest id that is larger than given.
        return curr[right][1];
    }
};

/**
 * Your SnapshotArray object will be instantiated and called as such:
 * SnapshotArray* obj = new SnapshotArray(length);
 * obj->set(index,val);
 * int param_2 = obj->snap();
 * int param_3 = obj->get(index,snap_id);
 */