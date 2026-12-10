/************************************************
inpost.cpp

	Assignment 7B

created by Syed Mohammed Ibaad Ul Haq
************************************************/

#include "inpost.h"
#include "mystack.h"
#include <stack>
#include <cctype>

int precedence(char op) {
    switch (op) {
        case '~': //unary negation
        case '^': //exponentiation
            return 3;
        case '*': //multiplication
        case '/': //division
            return 2;
        case '+': //addition
        case '-': //subtraction
            return 1;
        default:
            return 0;
    }
}

std::string convert(const std::string& infix)
{
    mystack opstack;
    std::string postfix;

    for (char token : infix)
    {
        if (islower(token) || isdigit(token))
        {
            

            postfix += token;
            postfix += ' '; 
        }
        else if (token == '(')
        {
           
            opstack.push(token);
        }
        else if (token == ')')
        {
            
            while (!opstack.empty() && opstack.top() != '(')
            {
                postfix += opstack.top();
                postfix += ' ';
                opstack.pop();
            }
            if (!opstack.empty() && opstack.top() == '(')
            {
                opstack.pop();
            }
        }
        else if (token == '~' || token == '^' || token == '*' || token == '/' || token == '+' || token == '-')
        {
            while (!opstack.empty() && precedence(opstack.top()) >= precedence(token))
            {
                postfix += opstack.top();
                postfix += ' ';
                opstack.pop();
            }
            opstack.push(token);
        }
    }

    while (!opstack.empty())
    {
        postfix += opstack.top();
        postfix += ' ';
        opstack.pop();
    }

    
    if (!postfix.empty())
    {
        postfix.pop_back();
    }

return postfix;
}




