// #define LEETCODE

#ifndef LEETCODE
#include <cassert>
#include <climits>
#include <cstdlib>
#include <iostream>
#include <stack>
using namespace std;
#endif

class Skiplist {
	struct Node {
		int val;
		Node *next, *down;
	} *root;
public:
	Skiplist() {
		root = new Node{INT_MIN};
	}
	bool search(int target) const {
		auto now = root;
		bool trueIn = false;
		while (now && now->val != target) {
			if (!now->next || target < now->next->val) now = now->down;
			else {
				now = now->next;
				trueIn = true;
			}
		}
		return now && trueIn;
	}
	void add(int num) {
		// num >= root->val (SEKAD)
		stack<Node*> st;
		st.push(root);
		while (st.top()) {
			while (st.top()->next && num > st.top()->next->val) st.top() = st.top()->next;
			st.push(st.top()->down);
		}
		Node* x = 0;
		unsigned r = rand();
		do {
			st.pop();
			st.top()->next = x = new Node{num, st.top()->next, x};
			r >>= 1;
		} while (st.size() > 1 && (r & 1));
		if (r & 1) {
			// Super duper extra bonus level
			root = new Node{root->val, x = new Node{num, 0, x}, root};
		}
	}
	bool erase(int num) {
		Node *now = root, *prev = 0;
		while (now && (!prev || now->val != num)) {
			if (now->next && now->next->val <= num) {
				now = (prev = now)->next;
			}
			else {
				now = now->down;
				if (prev) prev = prev->down;
			}
		}
		if (!now) return false;
		while (now) {
			while (prev->next != now) prev = prev->next;
			prev->next = now->next;
			prev = prev->down;
			auto temp = now;
			now = now->down;
			delete temp;
		}
		return true;
	}
	~Skiplist() {
		while (root) {
			auto i = root;
			root = root->down;
			while (i) {
				auto j = i->next;
				delete i;
				i = j;
			}
		}
	}
	#ifndef LEETCODE
	void print() {
		auto start = root;
		while (start) {
			auto now = start;
			while (now) {
				cout << now->val << "->";
				now = now->next;
			}
			start = start->down;
			cout << "nullptr\n";
		}
		cout << endl;
	}
	#endif
};

#ifndef LEETCODE
#define test 2
#if test == 1
int main() {
	Skiplist sl;
	sl.add(1);
	sl.print();
	sl.add(2);
	sl.print();
	sl.add(3);
	sl.print();
	assert(sl.search(0) == false); // return False
	sl.add(4);
	sl.print();
	assert(sl.search(1) == true); // return True
	assert(sl.erase(0) == false);  // return False, 0 is not in skiplist.
	sl.print();
	assert(sl.erase(1) == true);  // return True
	sl.print();
	assert(sl.search(1) == false); // return False, 1 has already been erased.
}
#elif test == 2
int main() {
	Skiplist sl;
	sl.add(9);
	sl.add(4);
	sl.add(5);
	sl.add(6);
	sl.add(9);
	assert(sl.erase(2) == false);
	assert(sl.erase(1) == false);
	sl.add(2);
	assert(sl.search(7) == false);
	assert(sl.search(4) == true);
	sl.add(5);
	sl.print();
	assert(sl.erase(6) == true);
	sl.print();
	assert(sl.search(5) == true);
	sl.add(6);
	sl.add(7);
	sl.add(4);
	assert(sl.erase(3) == false);
	assert(sl.search(6) == true);
	assert(sl.erase(3) == false);
	assert(sl.search(4) == true);
	assert(sl.search(3) == false);
	assert(sl.search(8) == false);
	assert(sl.erase(7) == true);
	assert(sl.erase(6) == true);
	assert(sl.search(7) == false);
	assert(sl.erase(4) == true);
	sl.add(1);
	sl.add(6);
	assert(sl.erase(3) == false);
	sl.add(4);
	assert(sl.search(7) == false);
	assert(sl.search(6) == true);
	assert(sl.search(1) == true);
	assert(sl.search(0) == false);
	assert(sl.search(3) == false);
}
#endif
#endif