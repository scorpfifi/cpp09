/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vmpianim <vmpianim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 14:13:33 by vmpianim          #+#    #+#             */
/*   Updated: 2026/01/20 13:16:58 by vmpianim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
# define PMERGEME_HPP

#include <vector>
#include <deque>
#include <iostream>
#include <sstream>
#include <cstdlib>
#include <sys/time.h>
#include <algorithm>

class PmergeMe
{
	private:
		std::vector<int>	_vector;
		std::deque<int> 	_deque;
		double				_vectorTime;
		double				_dequeTime;
		size_t				_size;
	public:
	// ============================================================================
	//  	CANONIQUE
	// ============================================================================
		PmergeMe();
		PmergeMe(const PmergeMe &copy);
		PmergeMe &operator=(const PmergeMe &affect);
		~PmergeMe();

		std::vector<size_t> generateJacobsthal(size_t n) const; 

	// ============================================================================
	//		PARSING
	// ============================================================================
		void	parse(int argc, char **argv);
		bool	isNumber(const std::string &str) const;
		int		StringToint(const std::string &str) const;
	// ============================================================================
	//		AFFICHAGE
	// ============================================================================
		void printContenairs(const std::string &label, std::vector<int> &cont) const;
		void printDeque(const std::string &label, std::deque<int> &cont) const;
		void display() const;
	// ============================================================================
	// 		FORD-JOHNSON VECTOR
	// ============================================================================
		void findPairsVector(const std::vector<int> &vec, std::vector<std::pair<int, int> > &pair, int &inpair, bool &isInpair);
		void sortLargeVector(std::vector<std::pair<int, int> > &pair);
		void PushAElementVector(const std::vector<std::pair<int, int > > &pair, std::vector<int> &vec);
		size_t binarySearchVector(const std::vector<int> vec, int value, size_t end);
		size_t findPosVector(const std::vector<int> &vec, int target);
		void	insertSmallVector(std::vector <int> &vec, const std::vector<std::pair<int, int> > &pair);
		void	insertInpairVector(std::vector<int> &vec, int inpair);
		void	fordJohnsonVector(std::vector<int> &vec);
	// ============================================================================
	// 		FORD-JOHNSON DEQUEE
	// ============================================================================
		void findPairsDequee(const std::deque<int> &deq, std::deque<std::pair<int, int> >&pair, int &inpair, bool &isInpair);
		void sortLargeDequee(std::deque<std::pair<int, int> > &pair);
		void PushAElementDequee(const std::deque<std::pair<int, int > > &pair, std::deque<int> &deq);
		size_t binarySearchDequee(const std::deque<int> deq, int value, size_t end);
		size_t findPosDequee(const std::deque<int> &deq, int target);
		void	insertSmallDequee(std::deque <int> &deq, const std::deque<std::pair<int, int> > &pair);
		void	insertInpairDequee(std::deque<int> &deq, int inpair);
		void	fordJohnsonDequee(std::deque<int> &deq);
		
		void sorte();
		std::vector<int> getVector() const;	
		std::deque<int> getDeque() const;

};



#endif