/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vmpianim <vmpianim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 14:46:07 by vmpianim          #+#    #+#             */
/*   Updated: 2026/01/14 12:29:04 by vmpianim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RPN_HPP
# define RPN_HPP

#include <iostream>
#include <string>
#include <stack>
#include <iostream>
#include <sstream>
#include <cctype>
class RPN
{
    private:
       std::stack <double> _stack;
    public:
        RPN();
        RPN(const RPN &copy);
        RPN & operator=(const RPN &assign);
        bool isOperator(const std::string& token) const;
        bool isNumber(const std::string& token) const;
        double getOperation(double a, double b, char op) const;
        bool processEvaluate(const std::string &expression);
        double getresult() const;
        ~RPN();
};



#endif