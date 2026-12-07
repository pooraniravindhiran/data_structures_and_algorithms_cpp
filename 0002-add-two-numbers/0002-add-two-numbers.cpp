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
 // TC- O(max(m,n))
 // SC- O(1)

class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode* dummy = new ListNode();
        ListNode* curr = dummy;
        int carry = 0;

        while(l1 or l2 or carry){
            int a = (l1==NULL) ? 0:l1->val;
            int b = (l2==NULL) ? 0:l2->val;
            if(l1)
                l1 = l1->next; 
            if(l2)
                l2 = l2->next;
            int sum = a+b+carry;
            // cout<<sum<<endl;
            carry = sum/10;
            sum = sum%10;
            ListNode* node = new ListNode(sum);
            curr->next = node;
            curr = node;
        }

        return dummy->next;
    }
};