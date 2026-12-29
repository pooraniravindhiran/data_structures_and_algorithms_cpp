// TC- O(n+llogl)
// SC- O(n+logl)

class UnionFind{
private:
    vector<int> parent;
    vector<int> rank;
public:
    int components;
    UnionFind(int n){
        components = n;
        rank.assign(n, 0);
        parent.assign(n, 0);
        for(int i=0; i<n; i++)
            parent[i] = i;
    }
    int find(int x){
        if(parent[x]!=x)
            parent[x] = find(parent[x]);
        return parent[x];
    }

    void unite(int x, int y){
        int px = find(x);
        int py = find(y);

        if(px==py)
            return;
        
        components--;

        if(rank[px]<rank[py])
            parent[px] = py;
        else if(rank[px]>rank[py])
            parent[py] = px;
        else{
            parent[px] = py;
            rank[py]++;
        }

    }
};

class Solution {
public:
    int earliestAcq(vector<vector<int>>& logs, int n) {
        sort(logs.begin(), logs.end());
        UnionFind uf(n);
        for(int i=0; i<logs.size(); i++){
            vector<int>& log = logs[i];
            uf.unite(log[1], log[2]);
            if(uf.components==1)
                return log[0];
        }
        return -1;
    }
};