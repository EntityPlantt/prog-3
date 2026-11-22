#include <cstdint>
#include <iostream>
#include <vector>

using std::size_t;
using std::cout;

// Не сме учеле за темплејти, па ќе користам harcoded typedef
typedef int T;

class LinkedList {
	struct NodeS {
		T value;
		NodeS *next;
	};
	typedef NodeS* Node;
	Node start;
public:
	LinkedList(): start(nullptr) {}
	LinkedList(size_t n, const T *arr) {
		if (!n) {
			start = nullptr;
			return;
		}
		Node x = start = new NodeS{*arr};
		for (size_t i = 1; i < n; i++) x = x->next = new NodeS{arr[i]};
	}
	bool empty() const {
		return !start;
	}
	size_t size() const {
		size_t i = 0;
		auto x = start;
		while (x) {
			x = x->next;
			++i;
		}
		return i;
	}
	Node front() const {
		return start;
	}
	Node back() const {
		auto x = start;
		if (!x) return x;
		while (x->next) x = x->next;
		return x;
	}
	Node push_back(const T &value) {
		if (empty()) return start = new NodeS{value, nullptr};
		return back()->next = new NodeS{value, nullptr};
	}
	Node push_front(const T &value) {
		return start = new NodeS{value, start};
	}
	Node at(size_t idx) const {
		auto x = start;
		while (idx && x) {
			--idx;
			x = x->next;
		}
		return x;
	}
	Node insert(Node x, const T &value) {
		if (!x) throw std::runtime_error("Trying to insert node after nullptr");
		return x->next = new NodeS{value, x->next};
	}
	Node insert_before(size_t idx, const T &value) {
		if (!idx) return push_front(value);
		return insert(at(idx - 1), value);
	}
	Node insert_after(size_t idx, const T &value) {
		return insert(at(idx), value);
	}
	Node cyclic_shift(size_t idx) {
		if (!idx) return start;
		Node x = at(--idx %= size());
		if (!x->next) return start;
		back()->next = start;
		start = x->next;
		x->next = nullptr;
		return start;
	}
	void erase(Node n) {
		if (n == start) {
			start = n->next;
			delete n;
			return;
		}
		auto x = start;
		while (x && x->next != n) x = x->next;
		if (!x) throw std::runtime_error("Node not in linked list!");
		x->next = n->next;
		delete n;
	}
	void print() {
		cout << "Linked List: ";
		if (empty()) cout << "(empty)";
		else {
			cout << start->value;
			for (auto x = start->next; x; x = x->next) {
				cout << " -> " << x->value;
			}
		}
		cout << std::endl;
	}
};

// class inheritance ќе стане многу messy и јас не сум извежбан да го правам тоа, па ќе ја куцам одново целата имплементација
class CircularLinkedList {
	struct NodeS {
		T value;
		NodeS *next;
	};
	typedef NodeS* Node;
	Node start;
public:
	CircularLinkedList(): start(nullptr) {}
	CircularLinkedList(size_t n, const T *arr) {
		if (!n) {
			start = nullptr;
			return;
		}
		Node x = start = new NodeS{*arr};
		for (size_t i = 1; i < n; i++) x = x->next = new NodeS{arr[i]};
		x->next = start;
	}
	bool empty() const {
		return !start;
	}
	size_t size() const {
		if (empty()) return 0;
		size_t i = 0;
		auto x = start;
		do {
			x = x->next;
			++i;
		} while (x != start);
		return i;
	}
	Node front() const {
		return start;
	}
	Node back() const {
		if (empty()) return nullptr;
		auto x = start;
		while (x->next != start) x = x->next;
		return x;
	}
	Node push_back(const T &value) {
		if (empty()) return start->next = start = new NodeS{value};
		return back()->next = new NodeS{value, start};
	}
	Node push_front(const T &value) {
		if (empty()) return start->next = start = new NodeS{value};
		return back()->next = start = new NodeS{value, start};
	}
	Node at(size_t idx) const {
		auto x = start;
		size_t sz = 0;
		while (idx) {
			--idx;
			++sz;
			x = x->next;
			if (x == start) idx %= sz;
		}
		return x;
	}
	Node insert(Node x, const T &value) {
		if (!x) throw std::runtime_error("Trying to insert node after nullptr");
		return x->next = new NodeS{value, x->next};
	}
	Node insert_before(size_t idx, const T &value) {
		if (!idx) return push_front(value);
		return insert(at(idx - 1), value);
	}
	Node insert_after(size_t idx, const T &value) {
		return insert(at(idx), value);
	}
	Node cyclic_shift(size_t idx) {
		return start = at(idx);
	}
	void erase(Node n) {
		if (start->next == start && n == start) return start = nullptr, delete n;
		auto x = start;
		while (x->next != n && x->next != start) x = x->next;
		if (x->next != n) throw std::runtime_error("Node not in circular linked list!");
		x->next = n->next;
		delete n;
	}
	void print() {
		cout << "Circular Linked List: ";
		if (empty()) cout << "(empty)";
		else {
			cout << start->value;
			for (auto x = start->next; x != start; x = x->next) {
				cout << " -> " << x->value;
			}
			cout << " (-> start)";
		}
		cout << std::endl;
	}
};

class DoublyLinkedList {
	struct NodeS {
		T value;
		NodeS *prev, *next;
	};
	typedef NodeS* Node;
	Node start;
public:
	DoublyLinkedList(): start(nullptr) {}
	DoublyLinkedList(size_t n, const T *arr) {
		if (!n) {
			start = nullptr;
			return;
		}
		Node x = start = new NodeS{*arr};
		for (size_t i = 1; i < n; i++) x = x->next = new NodeS{arr[i], x};
	}
	bool empty() const {
		return !start;
	}
	size_t size() const {
		size_t i = 0;
		auto x = start;
		while (x) {
			x = x->next;
			++i;
		}
		return i;
	}
	Node front() const {
		return start;
	}
	Node back() const {
		auto x = start;
		if (!x) return x;
		while (x->next) x = x->next;
		return x;
	}
	Node push_back(const T &value) {
		if (empty()) return start = new NodeS{value};
		const auto b = back();
		return b->next = new NodeS{value, b};
	}
	Node push_front(const T &value) {
		return start = start->prev = new NodeS{value, nullptr, start};
	}
	Node at(size_t idx) const {
		auto x = start;
		while (idx && x) {
			--idx;
			x = x->next;
		}
		return x;
	}
	Node insert(Node x, const T &value) {
		if (!x) throw std::runtime_error("Trying to insert node after nullptr");
		x->next = new NodeS{value, x, x->next};
		if (x->next->next) x->next->next->prev = x->next;
		return x->next;
	}
	Node insert_before(size_t idx, const T &value) {
		if (!idx) return push_front(value);
		return insert(at(idx - 1), value);
	}
	Node insert_after(size_t idx, const T &value) {
		return insert(at(idx), value);
	}
	Node cyclic_shift(size_t idx) {
		if (!idx) return start;
		Node x = at(--idx %= size());
		if (!x->next) return start;
		const auto b = back();
		(start->prev = b)->next = start;
		start = x->next;
		x->next->prev = nullptr;
		x->next = nullptr;
		return start;
	}
	void erase(Node n) {
		if (start == n) {
			start = n->next;
			n->next->prev = nullptr;
			return delete n;
		}
		if (n->next) n->next->prev = n->prev;
		if (n->prev) n->prev->next = n->next;
		delete n;
	}
	void print() {
		cout << "Doubly-Linked List: ";
		if (empty()) cout << "(empty)";
		else {
			cout << start->value;
			for (auto x = start->next; x; x = x->next) {
				cout << " <-> " << x->value;
			}
		}
		cout << std::endl;
	}
};

int main(int argc, char **argv) {
	if (argc != 3) {
		std::cerr << "Usage: " << *argv << " <arr size> <cyclic shift size>";
		return -1;
	}
	const size_t len = std::atoll(argv[1]), shiftlen = std::atoll(argv[2]);
	std::vector<int> vec(len);
	for (int &i : vec) i = rand() % 100;
	cout << "Vector:";
	for (int &i : vec) cout << ' ' << i;
	cout << '\n';
	LinkedList ll(vec.size(), vec.data());
	CircularLinkedList cll(vec.size(), vec.data());
	DoublyLinkedList dll(vec.size(), vec.data());
	ll.print();
	cll.print();
	dll.print();
	std::vector<int> vec2(vec.begin(), vec.begin() + shiftlen % len);
	std::copy(vec.begin() + shiftlen % len, vec.end(), vec.begin());
	std::copy(vec2.begin(), vec2.end(), vec.end() - shiftlen % len);
	cout << "\nCyclic shift by " << shiftlen << "...\n\nVector:";
	for (int &i : vec) cout << ' ' << i;
	cout << '\n';
	ll.cyclic_shift(shiftlen);
	ll.print();
	cll.cyclic_shift(shiftlen);
	cll.print();
	dll.cyclic_shift(shiftlen);
	dll.print();
}