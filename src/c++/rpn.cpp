#include "rpn.h"

#include <stack>
#include <stdexcept>
#include <algorithm>
#include <iostream>
#include <math.h>

bool useRadians = false;
const double PI = 3.14159265359;
bool rpn::isNumber(const char value) {
	return (value >= 48 && value <= 57) || value == '.';
}

bool rpn::isOperator(const char value) {
	return std::find(operators.begin(), operators.end(), value) != operators.end();
}
bool rpn::isLetter(const char value) {
	return (value >= 97 && value <= 122);
}
double rpn::calculate(double a, double b, char op) {
	switch (op) {
	case '+':
		return b + a;
		break;
	case '-':
		return b - a;
		break;
	case '*':
		return b * a;
		break;
	case '/':
		if (a == 0.0) return 0.0;
		return b / a;
		break;
	case '^':
		return pow(b, a);
		break;
	case '@':
		if (b == 0.0) return 1.0;
		return pow(a, 1.0 / b);
	default:
		return 0.0;
	}
}

void rpn::setUseRadians(bool b){
	useRadians=b;
}

double rpn::calculateFunc(double a, const std::string& funcName) {
	if (funcName == "sin") return sin(useRadians ? a : a*PI/180);
	else if (funcName == "cos") return cos(useRadians ? a : a*PI/180);
	else if (funcName == "tg") return sin(useRadians ? a : a*PI/180) / cos(useRadians ? a : a*PI/180);
	else if (funcName == "ctg") return cos(useRadians ? a : a*PI/180) / sin(useRadians ? a : a*PI/180);
	else if (funcName == "abs") return abs(a);
	else return 0.0;
}

std::string rpn::convertToRPN(const std::string& str)
{
	std::string input(str);
	std::string result = "";
	std::stack<std::string> s;
	input.erase(std::remove(input.begin(), input.end(), ' '), input.end()); //remove all spaces
	std::replace(input.begin(), input.end(), 'x', '*'); //some people may like to use x instead of * to multiply
	std::replace(input.begin(), input.end(), ':', '/'); //same goes with :
	unsigned inputSize = input.length();

	//If a negative number n is present change it to (0-n)
	//example 1: 5* -3 = 5*(0-3)
	//example 2: -12+5 = (0-12)+5

	//If a minus sign is present before parinthesis -(equation) change it to (0-(equation))
	//Also if a minus sign is present right after a left parinthesis ex (-2) change it to (0-2)
	//example 1: 3*-(3+3)=3*(0-(3+3))
	//example 2: 3 * (-3) = 3*(0-3)
	for (unsigned i = 0; i < inputSize; i++) {
		if (input[i] == '-' && inputSize - 1 > i && isNumber(input[i + 1])
			&& (i == 0 || (i > 0 && isOperator(input[i - 1])))) {
			input.insert(i, "0");
			input.insert(i, "(");
			i += 2;
			inputSize += 2;
			for (unsigned j = i + 1; j <= inputSize; j++) {
				if (j == inputSize) {
					input.insert(j, ")");
					inputSize++;
					break;
				}
				if (!isNumber(input[j])) {
					input.insert(j, ")");
					inputSize++;
					i++;
					break;
				}
			}
		}
		else if (input[i] == '-' && inputSize - 1 > i && input[i + 1] == '('
			&& (i == 0 || (i > 0 && isOperator(input[i - 1])))) {
			input.insert(i, "0");
			input.insert(i, "(");
			i += 2;
			inputSize += 2;
			for (unsigned j = i + 2; j < inputSize; j++) {
				//check if there is a parinthesis inside a parinthesis
				//example 1: -(5+(3*2)) = (0-(5+(3*2)))
				unsigned parinthesis_begin_count = 1;
				unsigned parinthesis_end_count = 0;
				if (input[j] == '(') parinthesis_begin_count++;
				else if (input[j] == ')')  parinthesis_end_count++;
				if (parinthesis_begin_count == parinthesis_end_count) {
					inputSize++;
					input.insert(j, ")");
					break;
				}
			}
		}
		else if (i + 1 < inputSize && input[i] == '(' && input[i + 1] == '-') {
			input.insert(i + 1, "0");
			inputSize++;
			i++;
		}

		//error pusta funkcja
		else if (i + 2 < inputSize && isLetter(input[i]) && input[i + 1] == '(' && input[i + 2] == ')') {
			return "";
		}
	}

	std::cout << "input: " << input << std::endl;
	for (unsigned i = 0; i < inputSize; i++) {


		//If the symbol is a number add it to the return value
		if (isNumber(input[i])) {
			std::string tmp = "";
			tmp.append(&input[i], 1);
			for (unsigned j = i + 1; j < inputSize; j++) {
				if (isNumber(input[j])) {
					tmp.append(&input[j], 1);
					i++;
				}
				else break;
			}
			result.append(tmp);
			result.append(" ");
		}
		// if the symbol is a function add it to the stack
		else if (isLetter(input[i])) {
			std::cout << "WYKRYTO LITERE" << std::endl;
			std::string mathFunction(1, input[i]);
			for (unsigned j = i + 1; j < inputSize; j++) {
				if (isLetter(input[j])) {
					mathFunction += input[j];
					i++;
					continue;
				}
				else break;
			}
			s.push(mathFunction);
		}
		//If the symbol is an operator
		else if (isOperator(input[i])) {

			//check if the - sign is followed by a number n. If it is, change it to 0-n.

			//1) as long as there is an operator at the top of the stack, o2 such that:

			//o1 is left associative and its order of execution is less than or equal to the order of o2,

			while (s.size() > 0 && isOperator(s.top()[0]) &&
				((s.top()[0] != '^' && operatorOrder.at(std::string(&input[i], 1)) <= operatorOrder.at(s.top()))
					|| (s.top()[0] == '^' && operatorOrder.at(std::string(&input[i], 1)) < operatorOrder.at(s.top())))) {
				//pop o2 off the stack and add it to the output queue and do again 1)
				result.append(s.top());
				result.append(" ");
				s.pop();
			}
			s.push(std::string(&input[i], 1));
		}
		//If the symbol is a left bracket add it to the stack
		else if (input[i] == '(') {
			s.push("(");
		}

		/*if the symbol is a right parenthesis then pop the operators off the stack and
		append them to the output queue, until the symbol at the top of the stack is a
		left parenthesis, when you get to that point, remove the left parenthesis from
		the stack without adding it to the output queue.
		*/

		else if (input[i] == ')') {
			while (!s.empty() && s.top() != "(") {
				if (!isOperator(s.top()[0])) return "";
				result.append(s.top());
				result.append(" ");
				s.pop();
			}
			if (s.empty()) return "";
			s.pop();
			if (s.size() > 0 && isLetter(s.top()[0])) {
				std::cout << "?";
				result.append(s.top());
				result.append(" ");
				s.pop();
			}
		}
		else return "";
	}
	//Add all of the remaining operators to the result.
	while (!s.empty()) {
		if (!isOperator(s.top()[0])) return "";
		result.append(s.top());
		result.append(" ");
		s.pop();
	}
	return result;
}

double rpn::calculateRPN(const std::string& str) {
	std::cout << "Calculating..." << std::endl;
	std::string input(str);
	std::replace(input.begin(), input.end(), 'x', '*'); //some people may like to use x instead of * to multiply
	std::replace(input.begin(), input.end(), ':', '/'); //same goes with :
	unsigned inputSize = input.length();
	std::stack<double> s;
	std::cout << "test1" << std::endl;
	if (input == "") return 0.0;
	for (unsigned i = 0; i < inputSize; i++) {

		//if the symbol is a number, add it to the stack
		if (isNumber(input[i])) {
			std::string tmp = "";
			tmp.append(&input[i], 1);
			for (unsigned j = i + 1; j < inputSize; j++) {
				if (isNumber(input[j])) {
					tmp.append(&input[j], 1);
					i++;
				}
				else break;
			}
			// The live preview also sees unfinished decimal literals.
			try {
				size_t consumed = 0;
				double value = std::stod(tmp, &consumed);
				if (consumed != tmp.size()) return 0.0;
				s.push(value);
			}
			catch (const std::invalid_argument&) { return 0.0; }
			catch (const std::out_of_range&) { return 0.0; }
		}
		//if the symbol is an operator, perform the calculation of two previous numbers.
		else if (isOperator(input[i])) {
			std::cout << "test2" << std::endl;
			if (s.size() < 2) return 0.0;
			double a = s.top();
			s.pop();
			double b = s.top();
			s.pop();

			if (input[i] == '/' && a == 0.0) return 0.0;
			s.push(calculate(a, b, input[i]));
		}
		else if (isLetter(input[i])) {
			std::string funcName(1, input[i]);
			std::cout << "WYKRYTO FUNKCJE\n";

			for (unsigned j = i + 1; j < input.length(); j++) {
				if (isLetter(input[j])) {
					i++;
					funcName += input[j];
				}
				else break;
			}
			std::cout << "NAZWA FUNKCJI: " << funcName << "\n";
			if (s.empty()) return 0.0;
			double a = s.top();
			s.pop();

			s.push(calculateFunc(a, funcName));

		}
		else if (input[i] != ' ') return 0.0;

	}
	return s.size() == 1 ? s.top() : 0.0;
}
