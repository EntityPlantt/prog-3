// #define LEETCODE

#ifndef LEETCODE
#include <climits>
#include <queue>
using namespace std;
#endif


#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;

template<typename T>
using ordered_set = tree<
	T,
	null_type,
	less<T>,
	rb_tree_tag,
	tree_order_statistics_node_update
>;

struct Router {
	int maxmem;
	queue<vector<int>> q;
	map<int, ordered_set<pair<int, int>>> m;

	Router(int memoryLimit): maxmem(memoryLimit) {}
	
	bool addPacket(int source, int destination, int timestamp) {
		if (m[destination].find({timestamp, source}) != m[destination].end()) return false;
		if (q.size() >= maxmem) forwardPacket();
		q.push({source, destination, timestamp});
		m[destination].insert({timestamp, source});
		return true;
	}
	
	vector<int> forwardPacket() {
		if (q.empty()) return {};
		auto x = q.front();
		q.pop();
		m[x[1]].erase({x[2], x[0]});
		return x;
	}
	
	int getCount(int destination, int startTime, int endTime) {
		auto &x = m[destination];
		return x.order_of_key({endTime, INT_MAX}) - x.order_of_key({startTime, INT_MIN});
	}
};

/**
 * Your Router object will be instantiated and called as such:
 * Router* obj = new Router(memoryLimit);
 * bool param_1 = obj->addPacket(source,destination,timestamp);
 * vector<int> param_2 = obj->forwardPacket();
 * int param_3 = obj->getCount(destination,startTime,endTime);
 */