#include<iostream>
using namespace std;
 struct ListNode {
    int val;
     ListNode *next;
     ListNode() : val(0), next(nullptr) {}
     ListNode(int x) : val(x), next(nullptr) {}
     ListNode(int x, ListNode *next) : val(x), next(next) {}
 };

class Solution {
public:

    ListNode* reverseList(ListNode* head) {
      ListNode* prev=nullptr;
      ListNode* curr=head;
      while(curr!=nullptr){
        ListNode* temp=curr->next;
        curr->next=prev;
        prev=curr;
        curr=temp;
        }
        return prev;

      }
};

int main(){
  ListNode node2(3,nullptr);
  ListNode node1(2,&node2);
  ListNode head(1,&node1);
  Solution sol;
  ListNode* r=sol.reverseList(&head);
  for (ListNode* p = r; p != nullptr; p = p->next) cout << p->val << " ";
}