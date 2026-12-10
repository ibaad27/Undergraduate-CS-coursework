/*************************************************
eval.cpp

		Assignment 8B

created by Syed Mohammed Ibaad Ul Haq
*************************************************/

#include "eval.h"
#include "mystack.h" 

int evaluate(const std::string& postfix) {
    mystack eval_stack;

    for (char token : postfix) {
        if (isspace(token))
{
        continue; //ignore spaces
}
        if (islower(token))
{
        //variable, calculating value and push it on stack
        eval_stack.push(token - 'a');
}
 else if (isdigit(token)) 
{
        //integer literal, push it onto the stack
        eval_stack.push(token - '0');
}
 else if (token == '~') 
{
        //negation operator
        int operand = eval_stack.top();
        eval_stack.pop();
        eval_stack.push(-operand);
} else if (token == '+' || token == '-' || token == '*' || token == '/' || token == '^') 
{
        //binary operator
        int right_operand = eval_stack.top();
        eval_stack.pop();
        int left_operand = eval_stack.top();
        eval_stack.pop();

            switch (token) {
                case '+':
                    eval_stack.push(left_operand + right_operand);
                    break;
                case '-':
                    eval_stack.push(left_operand - right_operand);
                    break;
                case '*':
                    eval_stack.push(left_operand * right_operand);
                    break;
                case '/':
                    if (right_operand == 0) {
                        std::cout << "*** Division by 0 ***" << std::endl;
                        eval_stack.push(0); //pushing 0 in case of division by zero
                    } else {
                        eval_stack.push(left_operand / right_operand);
                    }
                    break;
                case '^':
                    int result = 1;
                    for (int i = 0; i < right_operand; ++i) {
                        result *= left_operand;
                    }
                    eval_stack.push(result);
                    break;
            }
        }
    }

    return eval_stack.top();
}
