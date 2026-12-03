#include <iostream>
#include <vector>
#include <stack>
#include <cassert>
using namespace std;

struct Token {
	int64_t value;
	bool isNum;
	Token(char op): isNum(false), value(op) {}
	Token(int64_t num = 0): isNum(true), value(num) {}
	Token(const Token&) = default;
	Token& operator=(const Token&) = default;
	bool isBracket() const {
		return !isNum && (value == '(' || value == ')');
	}
};
typedef vector<Token> Tokens;

int64_t oper(char op, int64_t num1, int64_t num2) {
	switch (op) {
	case '+': return num1 + num2;
	case '-': return num1 - num2;
	case '*': return num1 * num2;
	case '/': return num1 / num2;
	}
}
Token oper(const Token &op, const Token &num1, const Token &num2) {
	assert(num1.isNum && num2.isNum && !op.isNum);
	return oper(char(op.value), num1.value, num2.value);
}

Tokens tokenize(const string &s) {
	Tokens t;
	for (size_t i = 0; i < s.size(); i++) {
		switch (s[i]) {
		case ' ':
		case '\t':
			break;
		case '0'...'9':
			t.emplace_back(0);
			while (i < s.size() && isdigit(s[i])) {
				t.back().value *= 10;
				t.back().value += s[i++] - '0';
			}
			--i;
			break;
		case '+':
		case '-':
		case '*':
		case '/':
		case '(':
		case ')':
			t.emplace_back(s[i]);
			break;
		default:
			throw runtime_error(format("tokenize: Unexpected character '{}' at pos {} of string", s[i], i));
		}
	}
	return t;
}

int64_t eval_prefix(const Tokens &t) {
	stack<Token> st;
	for (auto &i : t) {
		if (i.isBracket()) continue; // Brackets not needed for prefix notation
		st.push(i);
		bool suc;
		do {
			suc = false;
			if (!st.empty() && st.top().isNum) {
				auto or2 = st.top();
				st.pop();
				if (!st.empty() && st.top().isNum) {
					auto or1 = st.top();
					st.pop();
					if (!st.empty() && !st.top().isNum) {
						st.top() = oper(st.top(), or1, or2);
						suc = true;
					}
					if (!suc) st.push(or1);
				}
				if (!suc) st.push(or2);
			}
		} while (suc);
	}
	if (st.size() == 1 && st.top().isNum) return st.top().value;
	throw runtime_error("prefix eval: Incomplete expression");
}

int64_t eval_postfix(const Tokens &t) {
	stack<int64_t> st;
	for (auto &i : t) {
		if (i.isBracket()) continue; // Brackets not needed for postfix notation
		if (i.isNum) st.push(i.value);
		else if (st.size() > 1) {
			auto x = st.top();
			st.pop();
			st.top() = oper(char(i.value), st.top(), x);
		}
		else throw runtime_error("postfix eval: Invalid expression");
	}
	if (st.size() == 1) return st.top();
	throw runtime_error("postfix eval: Incomplete expression");
}

int64_t eval_infix(const Tokens &t) {
	stack<int64_t> nstack;
	stack<char> ostack;
	nstack.push(0);
	for (auto &i : t) {
		if (i.isNum) {
			nstack.push(i.value);
		}
		else {
			switch (i.value) {
			case '(':
				ostack.push('(');
				break;
			case ')':
				while (!ostack.empty() && ostack.top() != '(') {
					if (nstack.empty()) throw runtime_error("infix eval: Need 2 but got 0 operands left");
					auto y = nstack.top();
					nstack.pop();
					if (nstack.empty()) throw runtime_error("infix eval: Need 2 but got 1 operands left");
					nstack.top() = oper(ostack.top(), nstack.top(), y);
					ostack.pop();
				}
				if (ostack.empty()) throw runtime_error("infix eval: Bracket level negative");
				ostack.pop();
				break;
			case '+':
			case '-':
			case '*':
			case '/':
				if (!ostack.empty() && (ostack.top() == '*' || ostack.top() == '/')) {} // TODO: finish
				ostack.push(i.value);
			}
		}
	}
	if (nstack.size() == 1) return nstack.top();
	throw runtime_error("infix eval: Incomplete expression");
}

enum ExpressionType {
	INFIX,
	PREFIX,
	POSTFIX
};

int64_t eval(const Tokens &t, ExpressionType e) {
	switch (e) {
	case PREFIX: return eval_prefix(t);
	case INFIX: return eval_infix(t);
	case POSTFIX: return eval_postfix(t);
	}
}

int64_t eval(const string &s, ExpressionType e = INFIX) {
	return eval(tokenize(s), e);
}

int main() {
	assert(eval("2 + 2", INFIX) == 4);
	assert(eval("*+1 5-2 5", PREFIX) == -18);
	assert(eval("1 2 3 4 5++++", POSTFIX) == 15);
	assert(eval("((15+5)/4)*(10-3)+2", INFIX) == 37);
	assert(eval("100/(2*(4+6))-12/3+8", INFIX) == 9);
	assert(eval("(((3+7)*2-5)/3)*(4+1)", INFIX) == 25);
}