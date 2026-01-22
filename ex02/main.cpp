/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vmpianim <vmpianim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 23:39:10 by vmpianim          #+#    #+#             */
/*   Updated: 2026/01/19 15:53:38 by vmpianim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

int main(int argc, char **argv)
{
    try
    {
        std::vector <int> vec;
        std::deque <int> deq;
        PmergeMe sort;
        sort.parse(argc, argv);
        sort.sorte();                                                                                  
    }
    catch(const std::exception& e)
    {
        std::cout << e.what() << '\n';
    }
    
}