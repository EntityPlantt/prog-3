#include <iostream>
#include <stack>
using namespace std;

struct Oper {
	bool erase;
	int deleteNo;
	string appendStr;
};

stack<Oper> undost;

int main() {
	int q;
	cin >> q;
	string str;
	while (q--) {
		char t;
		cin >> t;
		if (t == '1') {
			string s;
			cin >> s;
			undost.push({true, static_cast<int>(s.size())});
			str += s;
		}
		else if (t == '2') {
			int k;
			cin >> k;
			undost.push({false, 0, str.substr(str.size() - k)});
			str.erase(str.end() - k, str.end());
		}
		else if (t == '3') {
			int x;
			cin >> x;
			cout << str[--x] << '\n';
		}
		else {
			if (undost.top().erase) str.erase(str.end() - undost.top().deleteNo, str.end());
			else str += undost.top().appendStr;
			undost.pop();
		}
	}
}