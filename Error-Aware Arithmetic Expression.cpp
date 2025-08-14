#include <iostream>
#include <stack>
#include <string>
#include <cctype>
#include <sstream>
using namespace std;
int precedence(char op) {
    if(op == '+'|| op == '-') return 1;
    if(op == '*'|| op == '/') return 2;
    return 0;
}
bool isOperator(char c) {
    return (c=='+' || c=='-' || c=='*' || c=='/');
}
bool areBracketsBalanced(const string &expr) {
    stack<char> s;
    for(char c : expr) {
        if(c == '(') s.push(c);
        else if(c == ')') {
            if(s.empty()) return false;
            s.pop();
        }
    }
    return s.empty();
}
bool isValidExpression(const string &expr) {
    if(expr.empty()) return false;
    if(!areBracketsBalanced(expr)) return false;
   
    bool lastWasOp = true; 
    for(size_t i=0; i<expr.size(); i++) {
        char c = expr[i];
        if(isspace(c)) continue;
        if(isOperator(c)) {
            if(lastWasOp) return false; 
            lastWasOp = true;
        }
        else if(isdigit(c) || c == '(' || c == ')') {
            lastWasOp = false;
        }
        else {
           
            return false;
        }
    }
    if(isOperator(expr.back())) return false;
    return true;
}
string infixToPostfix(const string &infix) {
    stack<char> s;
    string postfix = "";
    for(size_t i=0; i<infix.size(); i++) {
        char c = infix[i];
        if(isspace(c)) continue;
        if(isdigit(c)) {
            while(i < infix.size() && isdigit(infix[i])) {
                postfix += infix[i];
                i++;
            }
            postfix += ' '; 
            i--;
        }
        else if(c == '(') {
            s.push(c);
        }
        else if(c == ')') {
            while(!s.empty() && s.top() != '(') {
                postfix += s.top();
                postfix += ' ';
                s.pop();
            }
            if(!s.empty()) s.pop(); 
        }
        else if(isOperator(c)) {
            while(!s.empty() && precedence(s.top()) >= precedence(c)) {
                postfix += s.top();
                postfix += ' ';
                s.pop();
            }
            s.push(c);
        }
    }
    while(!s.empty()) {
        postfix += s.top();
        postfix += ' ';
        s.pop();
    }

    return postfix;
}
bool evaluatePostfix(const string &postfix, int &result) {
    stack<int> s;
    istringstream iss(postfix);
    string token;
    int step = 1;

    while(iss >> token) {
        if(isdigit(token[0])) {
            s.push(stoi(token));
        }
        else {
            if(s.size() < 2) return false; 
            int b = s.top(); s.pop();
            int a = s.top(); s.pop();

            cout << "Step " << step++ << ": ";
            switch(token[0]) {
                case '+':
                    cout << a << " + " << b << " = " << a+b << endl;
                    s.push(a+b);
                    break;
                case '-':
                    cout << a << " - " << b << " = " << a-b << endl;
                    s.push(a-b);
                    break;
                case '*':
                    cout << a << " * " << b << " = " << a*b << endl;
                    s.push(a*b);
                    break;
                case '/':
                    if(b == 0) {
                        cout << "Error: Division by zero" << endl;
                        return false;
                    }
                    cout << a << " / " << b << " = " << a/b << endl;
                    s.push(a/b);
                    break;
                default:
                    return false; 
            }
        }
    }

    if(s.size() != 1) return false; 

    result = s.top();
    return true;
}
int main() {
    string expr;

    while (true) {
        cout << "Enter arithmetic expression (or type 'exit' to quit): ";
        getline(cin, expr);
        if (expr == "exit" || expr == "quit") {
            cout << "Exiting program. Goodbye!" << endl;
            break;  
        }
    
        if (!isValidExpression(expr)) {
            cout << "Invalid expression syntax! Try again." << endl;
            continue;  
        }
        string postfix = infixToPostfix(expr);
        cout << "Postfix Expression: " << postfix << endl;

        int result;
        bool success = evaluatePostfix(postfix, result);

        if (success) {
            cout << "Final Result: " << result << endl;
        } else {
            cout << "Evaluation failed due to error." << endl;
        }
        cout << endl; 
    }
    return 0;
}