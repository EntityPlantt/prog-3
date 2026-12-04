#include <cassert>
#include <format>
#include <iostream>
#include <stack>
#include <vector>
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
	default: throw runtime_error(string("oper: Invalid operand: ") + op);
	}
}
Token oper(const Token &op, const Token &num1, const Token &num2) {
	assert(num1.isNum && num2.isNum && !op.isNum);
	return oper(char(op.value), num1.value, num2.value);
}

Tokens tokenize(const string &s, bool infix_negative_nums = false) {
	Tokens t;
	for (size_t i = 0; i < s.size(); i++) {
		switch (s[i]) {
		case ' ':
		case '\t':
			break;
		case '0'...'9':
			t.emplace_back(0L);
			while (i < s.size() && isdigit(s[i])) {
				t.back().value *= 10;
				t.back().value += s[i++] - '0';
			}
			--i;
			break;
		case '-':
			if (infix_negative_nums && i < s.size() - 1 && isdigit(s[i + 1]) && (t.empty() || !t.back().isNum && !(t.back().isBracket() && t.back().value == ')'))) {
				t.emplace_back(0L);
				++i;
				while (i < s.size() && isdigit(s[i])) {
					t.back().value *= 10;
					t.back().value -= s[i++] - '0';
				}
				--i;
				break;
			}
		case '+':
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

inline void infix_computeoper(stack<int64_t> &nstack, stack<char> &ostack) {
	if (nstack.empty()) throw runtime_error("infix eval: Need 2 but got 0 operands left");
	auto y = nstack.top();
	nstack.pop();
	if (nstack.empty()) throw runtime_error("infix eval: Need 2 but got 1 operands left");
	nstack.top() = oper(ostack.top(), nstack.top(), y);
	ostack.pop();
}

int64_t eval_infix(const Tokens &t) {
	stack<int64_t> nstack;
	stack<char> ostack;
	for (auto &i : t) {
		if (i.isNum) nstack.push(i.value);
		else {
			switch (i.value) {
			case '(':
				ostack.push('(');
				break;
			case ')':
				while (!ostack.empty() && ostack.top() != '(') infix_computeoper(nstack, ostack);
				if (ostack.empty()) throw runtime_error("infix eval: Bracket level negative");
				ostack.pop();
				break;
			case '+':
			case '-':
			case '*':
			case '/':
				if (!ostack.empty() && (ostack.top() == '*' || ostack.top() == '/')) infix_computeoper(nstack, ostack);
				if ((i.value == '+' || i.value == '-') && !ostack.empty() && (ostack.top() == '+' || ostack.top() == '-')) infix_computeoper(nstack, ostack);
				ostack.push(i.value);
			}
		}
	}
	while (!ostack.empty()) infix_computeoper(nstack, ostack);
	if (nstack.size() == 1) return nstack.top();
	throw runtime_error("infix eval: Incomplete expression, nstack size=" + to_string(nstack.size()));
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
	default: throw runtime_error("Invalid expression type: " + to_string(e));
	}
}

int64_t eval(const string &s, ExpressionType e = INFIX) {
	cout << s << " type:" << (e == INFIX ? "INFIX" : e == PREFIX ? "PREFIX" : "POSTFIX") << " = ";
	auto x = eval(tokenize(s, e == INFIX), e);
	cout << x << endl;
	return x;
}

int main() {
	assert(eval("2 + 2", INFIX) == 4);
	assert(eval("*+1 5-2 5", PREFIX) == -18);
	assert(eval("1 2 3 4 5++++", POSTFIX) == 15);
	assert(eval("((15+5)/4)*(10-3)+2", INFIX) == 37);
	assert(eval("100/(2*(4+6))-12/3+8", INFIX) == 9);
	assert(eval("(((3+7)*2-5)/3)*(4+1)", INFIX) == 25);
	assert(eval("-2-2", INFIX) == -4);
}