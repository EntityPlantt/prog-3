// #define LEETCODE

#ifndef LEETCODE
#include <stack>
using std::stack;

struct ListNode {
	int val;
	ListNode *next;
	ListNode() : val(0), next(nullptr) {}
	ListNode(int x) : val(x), next(nullptr) {}
	ListNode(int x, ListNode *next) : val(x), next(next) {}
};
#endif

struct Solution {
	ListNode* doubleIt(ListNode* head) {
		stack<ListNode*> s;
		while (head) {
			s.push(head);
			head = head->next;
		}
		bool carry = false;
		while (!s.empty()) {
			head = s.top();
			s.pop();
			head->val = head->val * 2 + carry;
			if (head->val > 9) {
				head->val -= 10;
				carry = true;
			}
			else carry = false;
		}
		if (carry) {
			head = new ListNode(1, head);
		}
		return head;
	}
};