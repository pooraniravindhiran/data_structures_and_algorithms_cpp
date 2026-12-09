/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
 // TC- O(nlogk)
 // SC- O(k)

class Solution {
private:
public:
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        auto cmp = [&](ListNode* a, ListNode*b){return a->val>b->val;};
        priority_queue<ListNode*, vector<ListNode*>, decltype(cmp)> min_heap(cmp);

        for(ListNode* list:lists){
            if(list)
                min_heap.push(list);
        }

        ListNode* dummy = new ListNode();
        ListNode* curr = dummy;
        while(!min_heap.empty()){
            // pop
            ListNode* node = min_heap.top();
            min_heap.pop();

            curr->next = node;
            curr = node;

            if(node->next)
                min_heap.push(node->next);
        }
        return dummy->next;
    }
};