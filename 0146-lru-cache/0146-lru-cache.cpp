// SC- O(capacity)

class LRUCache {
private:
    struct ListNode{
        int val;
        int key;
        ListNode* prev;
        ListNode* next;

        ListNode(int k, int v):key(k), val(v){
            prev = NULL;
            next = NULL;
        }
    };

    ListNode* head = new ListNode(-1, -1);
    ListNode* tail = new ListNode(-1, -1);

    int capacity;
    unordered_map<int, ListNode*> mp;

    void remove(ListNode* node){
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    void add(ListNode* node){
        tail->prev->next = node;
        node->next = tail;
        node->prev = tail->prev;
        tail->prev = node;
    }
public:
    LRUCache(int capacity) {
        // TC- O(1)
        this->capacity = capacity;
        head->next = tail;
        tail->prev = head;
    }

    ~LRUCache(){
        for(auto& p:mp)
            delete p.second;
        delete head;
        delete tail;
    }
    
    int get(int key) {
        // TC- O(1)

        if(mp.find(key)==mp.end())
            return -1;
        
        ListNode* node = mp[key];

        // make it most recently used
        remove(node);
        add(node);

        return node->val;
    }
    
    void put(int key, int value) {
        // TC- O(1)

        if(mp.find(key)!=mp.end()){
            ListNode* node = mp[key];
            node->val = value;
            remove(node);
            add(node);
            return;
        }

        ListNode* node = new ListNode(key, value);
        add(node);
        mp[key] = node;

        if(mp.size()>capacity){
            ListNode* lru = head->next;
            mp.erase(lru->key);
            remove(lru);
            delete(lru);
        }
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */