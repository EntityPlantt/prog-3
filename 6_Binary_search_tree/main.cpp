/*
1. Implement BST: add, deleteTree, traverse in all orders 
2. print the tree (po nivoa)
3. Implement task 1. without recursion
4. Implement BST with storage as an array, without pointers
5. Find the max, min elements in a BST
6. Find avg value of the BST
*/
#include <functional>
#include <iostream>
#include <stack>
#include <queue>
using namespace std;

enum TraverseOrder { PREORDER = -1, INORDER, POSTORDER };
struct BST { int val; BST *left, *right; };
struct BSTnp { int val; size_t left, right; };

typedef vector<BSTnp> BSTArray;
constexpr size_t NPTR = -1;

typedef vector<int> BSTArray_DumbImpl;
constexpr int DUMBIMPL_NULL = 952578921;

const length_error bstempty("BST is empty");

BST *add(BST *t, int v) {
	if (!t) return new BST{v};
	if (v < t->val) t->left = add(t->left, v);
	else if (t->val < v) t->right = add(t->right, v);
	return t;
}

void deleteTree(BST *t) {
	if (!t) return;
	deleteTree(t->left);
	deleteTree(t->right);
	delete t;
}

void traverse(const BST *t, const function<void(int)> &f, TraverseOrder o = INORDER) {
	if (!t) return;
	if (o == PREORDER) f(t->val);
	traverse(t->left, f, o);
	if (o == INORDER) f(t->val);
	traverse(t->right, f, o);
	if (o == POSTORDER) f(t->val);
}

void print(const BST *t) {
	vector<const BST*> v{t}, w;
	bool nn;
	do {
		nn = false;
		w.clear();
		for (auto i : v) {
			if (i) {
				cout << i->val;
				w.push_back(i->left);
				w.push_back(i->right);
				if (i->left || i->right) nn = true;
			}
			else {
				cout << '/';
				w.push_back(nullptr);
				w.push_back(nullptr);
			}
			cout << ' ';
		}
		cout << endl;
		v.swap(w);
	} while (nn);
}

void print(const BSTArray &t) {
	vector<size_t> v{0}, w;
	bool nn;
	do {
		nn = false;
		w.clear();
		for (auto i : v) {
			if (i != NPTR) {
				cout << t[i].val;
				w.push_back(t[i].left);
				w.push_back(t[i].right);
				if (t[i].left || t[i].right) nn = true;
			}
			else {
				cout << '/';
				w.push_back(NPTR);
				w.push_back(NPTR);
			}
			cout << ' ';
		}
		cout << endl;
		v.swap(w);
	} while (nn);
}

void print(const BSTArray_DumbImpl &t) {
	for (size_t i = 0; i < t.size(); i++) {
		if (popcount(i + 1) == 1) cout << '\n';
		if (t[i] == DUMBIMPL_NULL) cout << '/';
		else cout << t[i];
	}
	cout << '\n';
}

BST *norecurse_add(BST *t, int v) {
	if (!t) return new BST{v};
	auto x = t;
	while (true) {
		if (x->val == v) break;
		if (x->val < v) {
			if (!x->right) {
				x->right = new BST{v};
				break;
			}
			x = x->right;
		}
		else {
			if (!x->left) {
				x->left = new BST{v};
				break;
			}
			x = x->left;
		}
	}
	return t;
}

void norecurse_deleteTree(BST *t) {
	if (!t) return;
	queue<BST*> s;
	s.push(t);
	while (!s.empty()) {
		if (s.front()->left) s.push(s.front()->left);
		if (s.front()->right) s.push(s.front()->right);
		delete s.front();
		s.pop();
	}
}

void norecurse_traverse(const BST *t, const function<void(int)> &f, TraverseOrder o = INORDER) {
	if (!t) return;
	stack<pair<const BST*, char>> s;
	s.emplace(t, 0);
	while (!s.empty()) {
		switch (s.top().second++) {
		case 0:
			if (o == PREORDER) f(s.top().first->val);
			if (s.top().first->left) s.emplace(s.top().first->left, 0);
			break;
		case 1:
			if (o == INORDER) f(s.top().first->val);
			if (s.top().first->right) s.emplace(s.top().first->right, 0);
			break;
		case 2:
			if (o == POSTORDER) f(s.top().first->val);
			s.pop();
		}
	}
}

void add(BSTArray &t, int v) {
	if (t.empty()) return t.push_back({v, NPTR, NPTR});
	size_t i = 0;
	while (true) {
		if (t[i].val == v) return;
		if (t[i].val < v) {
			if (t[i].right == NPTR) {
				t[i].right = t.size();
				break;
			}
			i = t[i].right;
		}
		else {
			if (t[i].left == NPTR) {
				t[i].left = t.size();
				break;
			}
			i = t[i].left;
		}
	}
	t.push_back({v, NPTR, NPTR});
}

inline void deleteTree(BSTArray &t) {
	// For completion; воопшто нема потреба од оваа работа
	t.clear();
}

void traverse(const BSTArray &t, const function<void(int)> &f, TraverseOrder o = INORDER, size_t i = 0) {
	if (i >= t.size()) return;
	if (o == PREORDER) f(t[i].val);
	traverse(t, f, o, t[i].left);
	if (o == INORDER) f(t[i].val);
	traverse(t, f, o, t[i].right);
	if (o == POSTORDER) f(t[i].val);
}

void add(BSTArray_DumbImpl &t, int v) {
	size_t i = 0;
	while (true) {
		if (t.size() <= i) t.resize(max<size_t>(2, t.size() << 1), DUMBIMPL_NULL);
		if (t[i] == DUMBIMPL_NULL) t[i] = v;
		if (t[i] == v) return;
		i = i * 2 + 1 + (t[i] < v);
	}
}

inline void deleteTree(BSTArray_DumbImpl &t) {
	// Исто тука
	t.clear();
}

void traverse(const BSTArray_DumbImpl &t, const function<void(int)> &f, TraverseOrder o = INORDER, size_t i = 0) {
	if (i >= t.size() || t[i] == DUMBIMPL_NULL) return;
	if (o == PREORDER) f(t[i]);
	traverse(t, f, o, 2 * i + 1);
	if (o == INORDER) f(t[i]);
	traverse(t, f, o, 2 * i + 2);
	if (o == POSTORDER) f(t[i]);
}

int min(const BST *t) {
	if (!t) throw bstempty;
	if (!t->left) return t->val;
	return min(t->left);
}

int norecurse_min(const BST *t) {
	if (!t) throw bstempty;
	while (t->left) t = t->left;
	return t->val;
}

int min(const BSTArray &t) {
	if (t.empty()) throw bstempty;
	size_t i = 0;
	while (t[i].left != NPTR) i = t[i].left;
	return t[i].val;
}

int min(const BSTArray_DumbImpl &t) {
	if (t.empty()) throw bstempty;
	size_t i = 0;
	while (2 * i + 1 < t.size() && t[2 * i + 1] != DUMBIMPL_NULL) i = 2 * i + 1;
	return t[i];
}

int max(const BST *t) {
	if (!t) throw bstempty;
	if (!t->right) return t->val;
	return max(t->right);
}

int norecurse_max(const BST *t) {
	if (!t) throw bstempty;
	while (t->right) t = t->right;
	return t->val;
}

int max(const BSTArray &t) {
	if (t.empty()) throw bstempty;
	size_t i = 0;
	while (t[i].right != NPTR) i = t[i].right;
	return t[i].val;
}

int max(const BSTArray_DumbImpl &t) {
	if (t.empty()) throw bstempty;
	size_t i = 0;
	while (2 * i + 2 < t.size() && t[2 * i + 2] != DUMBIMPL_NULL) i = 2 * i + 2;
	return t[i];
}

float avg(const BST *t) {
	if (!t) throw bstempty;
	int64_t sum = 0;
	size_t sz = 0;
	traverse(t, [&sum, &sz](int x) {
		++sz;
		sum += x;
	});
	return sum / float(sz);
}

float norecurse_avg(const BST *t) {
	if (!t) throw bstempty;
	int64_t sum = 0;
	size_t sz = 0;
	norecurse_traverse(t, [&sum, &sz](int x) {
		++sz;
		sum += x;
	});
	return sum / float(sz);
}

float avg(const BSTArray &t) {
	if (t.empty()) throw bstempty;
	int64_t sum = 0;
	size_t sz = 0;
	traverse(t, [&sum, &sz](int x) {
		++sz;
		sum += x;
	});
	return sum / float(sz);
}

float avg(const BSTArray_DumbImpl &t) {
	if (t.empty()) throw bstempty;
	int64_t sum = 0;
	size_t sz = 0;
	traverse(t, [&sum, &sz](int x) {
		++sz;
		sum += x;
	});
	return sum / float(sz);
}

int main() {
	BST *t1 = 0, *t2 = 0;
	BSTArray t3;
	BSTArray_DumbImpl t4;
	for (int i : {5, 8, 2, 3, 4, 1, 6, 7}) {
		t1 = add(t1, i);
		t2 = norecurse_add(t2, i);
		add(t3, i);
		add(t4, i);
	}
	cout << "Min: " << min(t1) << ' ' << norecurse_min(t2) << ' ' << min(t3) << ' ' << min(t4) << '\n';
	cout << "Max: " << max(t1) << ' ' << norecurse_max(t2) << ' ' << max(t3) << ' ' << max(t4) << '\n';
	cout << "Avg: " << avg(t1) << ' ' << norecurse_avg(t2) << ' ' << avg(t3) << ' ' << avg(t4) << '\n';

	print(t1);

	deleteTree(t1);
	norecurse_deleteTree(t2);
	deleteTree(t3);
	deleteTree(t4);
}