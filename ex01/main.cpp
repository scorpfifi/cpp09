/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vmpianim <vmpianim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 14:45:46 by vmpianim          #+#    #+#             */
/*   Updated: 2026/01/14 12:33:31 by vmpianim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        std::cout << "Error" << std::endl;
        return 1;
    }

    RPN rpn;

    if (rpn.processEvaluate(argv[1]))
    {
        std::cout << rpn.getresult() << std::endl;
        return 0;
    }

    return 1;
}