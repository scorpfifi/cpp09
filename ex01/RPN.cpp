/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vmpianim <vmpianim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 14:46:16 by vmpianim          #+#    #+#             */
/*   Updated: 2026/01/14 12:34:53 by vmpianim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

RPN::RPN()
{
}
RPN::RPN(const RPN &copy) : _stack(copy._stack)
{
}
RPN &RPN::operator=(const RPN &assign)
{
    if (this != &assign)
    {
        _stack = assign._stack;
    }
    return (*this);
}

bool RPN::isOperator(const std::string &token) const
{
    if (token.length() == 1 && (token[0] == '-' || token[0] == '+' || token[0] == '*' || token[0] == '/'))
        return (true);
    else
        return (false);
}

bool RPN::isNumber(const std::string& token) const
{
    size_t start = 0;
    
    if (token.empty())
        return (false);
    if (token[0] == '-' && token.length() > 1)
        start = 1;
    for (size_t i = 0; i < token.length(); i++)
    {
        if (!isdigit(token[i]))
            return (false);
    }
    std::istringstream iss(token);
    int num;
    iss >> num;
    if (num > 10)
        return (false);
    else
        return (true);
}

double RPN::getOperation(double a, double b, char op) const
{
    switch (op)
    {
        case '+' : 
            return (a + b);
        case '-' :
            return (a - b);
        case '*' :
            return (a * b);
        case '/' :
            if (b == 0)
            {
                std::cout << "Error: division by zero" << std::endl;
                return (0);
            }
            return (a / b);
        default:
            return (0);
    }
}
 
bool RPN::processEvaluate(const std::string &expression)
{
    std::istringstream iss(expression);
    std::string token;

    while (iss >> token)
    {
        if (isNumber(token))
        {
            std::istringstream issconvert(token);
            double num;
            issconvert >> num;
            _stack.push(num);
        }
        else if (isOperator(token))
        {
            if (_stack.size() < 2)
            {
                std::cout << "ERROR" << std::endl;
                return (false);
            }
            double b = _stack.top();
            _stack.pop();
            double a = _stack.top();
            _stack.pop();
            
            double result = getOperation(a, b, token[0]);
            _stack.push(result);
        }
        else
        {
            std::cout << "ERROR" << std::endl;
            return (false);
        }
    }
    if (_stack.size() != 1)
    { 
        std::cout << "ERROR" << std::endl;
        return (false);
    }
    return(true);
}

double RPN::getresult() const
{
    if(_stack.empty())
        return (0);
    return (_stack.top());     
}

RPN::~RPN()
{
}