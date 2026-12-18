// #define LEETCODE

#ifndef LEETCODE
#include <string>
using std::string;
#endif

class TextEditor {
	string st1, st2;
	string preview() {
		return st1.size() < 10 ? st1 : st1.substr(st1.size() - 10);
	}
public:
	TextEditor() = default;
	void addText(string text) {
		st1 += text;
	}
	int deleteText(int k) {
		if (k > st1.size()) k = st1.size();
		st1.erase(st1.end() - k, st1.end());
		return k;
	}
	string cursorLeft(int k) {
		while (k-- && st1.size()) {
			st2 += st1.back();
			st1.pop_back();
		}
		return preview();
	}
	string cursorRight(int k) {
		while (k-- && st2.size()) {
			st1 += st2.back();
			st2.pop_back();
		}
		return preview();
	}
};