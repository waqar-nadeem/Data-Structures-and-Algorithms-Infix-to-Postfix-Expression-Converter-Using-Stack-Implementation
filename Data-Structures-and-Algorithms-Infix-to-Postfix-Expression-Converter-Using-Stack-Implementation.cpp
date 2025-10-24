#include <iostream>
#include <cstring>
#include <cctype>
using namespace std;

int precedence(char c) {
    if (c == '+' || c == '-') return 1;
    if (c == '*' || c == '/') return 2;
    return 0;
}

void infixToPostfix(const char* infix, char* postfix) {
    int n = strlen(infix);
    char stack[n];
    int top = -1;
    int k = 0;
    
    for (int i = 0; i < n; i++) {
        char c = infix[i];
        
        if (isspace(c)) {
            continue;
        }
        
        if (isalnum(c)) {
            postfix[k++] = c;
        }
        else if (c == '(') {
            stack[++top] = c;
        }
        else if (c == ')') {
            while (top != -1 && stack[top] != '(') {
                postfix[k++] = stack[top--];
            }
            top--; // pop the '('
        }
        else {
            while (top != -1 && precedence(stack[top]) >= precedence(c)) {
                postfix[k++] = stack[top--];
            }
            stack[++top] = c;
        }
    }
    
    while (top != -1) {
        postfix[k++] = stack[top--];
    }

    postfix[k] = '\0';
}

int main() {
    char infix[100];  // buffer to hold user input
    char postfix[100];

    cout << "Enter an infix expression: ";
    cin.getline(infix, 100);

    infixToPostfix(infix, postfix);
    cout << "Postfix Expression: " << postfix << endl;

    return 0;
}
