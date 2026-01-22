/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vmpianim <vmpianim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 23:18:32 by vmpianim          #+#    #+#             */
/*   Updated: 2026/01/20 13:49:32 by vmpianim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

PmergeMe::PmergeMe(/* args */) : _vectorTime(0), _dequeTime(0), _size(0)
{
}

PmergeMe::PmergeMe(const PmergeMe &copy)
{
    *this = copy;
}
std::vector<int> PmergeMe::getVector() const
{
    return _vector;
}

std::deque<int> PmergeMe::getDeque() const
{
    return _deque;
}

PmergeMe &PmergeMe::operator=(const PmergeMe &affect)
{
    if (this != &affect)
    {
        _vector = affect._vector;
        _deque = affect._deque;
        _vectorTime = affect._vectorTime;
        _dequeTime = affect._dequeTime;
        _size = affect._size;
    }
    return (*this);
}

std::vector<size_t> PmergeMe::generateJacobsthal(size_t n) const 
{
    std::vector<size_t> jacobsthal;
    if (n == 0)
        return jacobsthal;
    jacobsthal.push_back(0);
    if (n == 1)
        return jacobsthal;
    jacobsthal.push_back(1);
    size_t idx = 2;
    while (true)
    {
        size_t next = jacobsthal[idx - 1] + 2 * jacobsthal[idx - 2];
        if (next >= n)
            break;
        jacobsthal.push_back(next);
        idx++;
    }
    return jacobsthal;
}

bool PmergeMe::isNumber(const std::string &str) const
{
    if (str.empty())
        return (false);
    for (size_t i = 0; i < str.length(); i++)
    {
        if (!isdigit(str[i]))
            return (false);
    }
    return (true);
}

int PmergeMe::StringToint(const std::string &str) const
{
    std::istringstream issInt(str);
    long num;

    issInt >> num;
    if (num < 0 || num > 2147483647)
        throw std::runtime_error("ERROR");

    return (static_cast<int>(num));
}

void PmergeMe::parse(int argc, char **argv)
{
    (void)argv;
    if (argc < 2)
        throw std::runtime_error("ERROR");
    for (int i = 1; i < argc; i++)
    {
        std::string str = argv[i];
        if (!isNumber(str))
            throw std::runtime_error("ERROR");
        int num = StringToint(str);
        _vector.push_back(num);
        _deque.push_back(num);
    }
    _size = _vector.size();
    if (_size == 0)
        throw std::runtime_error("ERROR");
}

void PmergeMe::printContenairs(const std::string &label, std::vector<int> &cont) const
{
    std::cout << label;
    for (size_t i = 0; i < cont.size(); i++)
    {
        std::cout << cont[i];
        if (i < cont.size() - 1)
            std::cout << " ";
    }
    std::cout << std::endl;
}

void PmergeMe::printDeque(const std::string &label, std::deque<int> &cont) const
{
    std::cout << label;
    for (size_t i = 0; i < cont.size(); i++)
    {
        std::cout << cont[i];
        if (i < cont.size() - 1)
            std::cout << " ";
    }
    std::cout << std::endl;
}

void PmergeMe::display() const
{
    std::cout << "Time to process a range of " << _size
              << " elements with std::vector : "
              << _vectorTime << " us" << std::endl;

    std::cout << "Time to process a range of " << _size
              << " elements with std::deque : "
              << _dequeTime << " us" << std::endl;
}

// -----------------------------------------------VECTOR---------------------------------------------//
void PmergeMe::findPairsVector(const std::vector<int> &vec, std::vector<std::pair<int, int> > &pair, int &inpair, bool &isInpair)
{
    size_t n = vec.size();
    pair.clear();
    isInpair = false;

    for (size_t i = 0; i + 1 < n; i += 2)
    {
        if (vec[i] > vec[i + 1])
            pair.push_back(std::make_pair(vec[i], vec[i + 1]));
        else
            pair.push_back(std::make_pair(vec[i + 1], vec[i]));
            
    }
    if (n % 2 != 0)
    {
        inpair = vec[n - 1];
        isInpair = true;
    }
}

void PmergeMe::sortLargeVector(std::vector<std::pair<int, int> > &pair)
{
    if (pair.size() <= 1)
        return ;
    std::vector<int> large;
    for (size_t i = 0; i < pair.size(); i++)
        large.push_back(pair[i].first);
    fordJohnsonVector(large);
    for (size_t i = 0; i < pair.size(); i++)
    {
        for (size_t j = 0; j < pair.size(); j++)
        {
            if (pair[j].first == large[i])
            {
                std::pair<int, int> temp = pair[i];
                pair[i] = pair[j];
                pair[j] = temp;
                break;
            }
            
        }
        
    } 
}

void PmergeMe::PushAElementVector(const std::vector<std::pair<int, int > > &pair, std::vector<int> &vec)
{
    vec.clear();
    if(pair.empty())
        return;
    vec.push_back(pair[0].second);
    for (size_t i = 0; i < pair.size(); i++)
    {
        vec.push_back(pair[i].first);
    }
}

size_t PmergeMe::binarySearchVector(const std::vector<int> vec, int value, size_t end)
{
    size_t pos = 0;
    std::vector<int>::const_iterator it;
    
    it = std::lower_bound(vec.begin(), vec.begin() + end, value);
    pos = it - vec.begin();
    return (pos);
}

size_t PmergeMe::findPosVector(const std::vector<int> &vec, int target)
{
    for (size_t i = 0; i < vec.size(); i++)
    {
        if (vec[i] ==  target)
            return (i);
    }
     return (vec.size());   
}

void PmergeMe::insertSmallVector(std::vector <int> &vec, const std::vector<std::pair<int, int> > &pair)
{
    if (pair.size() <= 1)
        return ;
    std::vector<size_t> jacob = generateJacobsthal(pair.size());
    std::vector<bool> isInsert(pair.size(), false);
    isInsert[0] = true;
    
    for (size_t i = 1; i < jacob.size(); i++)
    {
        size_t current = jacob[i];
        size_t previous = jacob[i - 1];
        for (size_t j = current; (j > previous) && (j < pair.size()); j++)
        {
            if (!isInsert[j])
            {
                int small = pair[j].second;
                int large = pair[j].first;
                size_t largePos = findPosVector(vec, large);
                size_t binPos = binarySearchVector(vec, small, largePos);
                vec.insert(vec.begin() + binPos, small);
                isInsert[j] = true;
            }
        }
        
    }
}

void PmergeMe::insertInpairVector(std::vector<int> &vec, int inpair)
{
    size_t pos = binarySearchVector(vec, inpair, vec.size());
    vec.insert(vec.begin() + pos, inpair);  
}

void PmergeMe::fordJohnsonVector(std::vector<int> &vec)
{
    if (vec.size() <= 1)
        return ;
    std::vector<std::pair<int, int> > pair;
    int inpair = 0;
    bool isinpair = false;
    findPairsVector(vec, pair, inpair, isinpair);
    sortLargeVector(pair);
     std::vector<int> vecMain;
     PushAElementVector(pair, vecMain);
    insertSmallVector(vecMain, pair);
    if (isinpair)
        insertInpairVector(vecMain, inpair);
    vec = vecMain;    
}


// -----------------------------------------------DEQUEE---------------------------------------------//

void PmergeMe::findPairsDequee(const std::deque<int> &deq, std::deque<std::pair<int, int> > &pair, int &inpair, bool &isInpair)
{
    size_t n = deq.size();
    pair.clear();
    isInpair = false;

    for (size_t i = 0; i + 1 < n; i += 2)
    {
        if (deq[i] > deq[i + 1])
            pair.push_back(std::make_pair(deq[i], deq[i + 1]));
        else
            pair.push_back(std::make_pair(deq[i + 1], deq[i]));
            
    }
    if (n % 2 != 0)
    {
        inpair = deq[n - 1];
        isInpair = true;
    }
}

void PmergeMe::sortLargeDequee(std::deque<std::pair<int, int> > &pair)
{
    if (pair.size() <= 1)
        return ;
    std::deque<int> large;
    for (size_t i = 0; i < pair.size(); i++)
        large.push_back(pair[i].first);
    fordJohnsonDequee(large);
    for (size_t i = 0; i < pair.size(); i++)
    {
        for (size_t j = 0; j < pair.size(); j++)
        {
            if (pair[j].first == large[i])
            {
                std::pair<int, int> temp = pair[i];
                pair[i] = pair[j];
                pair[j] = temp;
                break;
            }
            
        }
        
    } 
}

void PmergeMe::PushAElementDequee(const std::deque<std::pair<int, int > > &pair, std::deque<int> &deq)
{
    deq.clear();
    if(pair.empty())
        return;
    deq.push_back(pair[0].second);
    for (size_t i = 0; i < pair.size(); i++)
    {
        deq.push_back(pair[i].first);
    }
}

size_t PmergeMe::binarySearchDequee(const std::deque<int> deq, int value, size_t end)
{
    size_t pos = 0;
    std::deque<int>::const_iterator it;
    
    it = std::lower_bound(deq.begin(), deq.begin() + end, value);
    pos = it - deq.begin();
    return (pos);
}

size_t PmergeMe::findPosDequee(const std::deque<int> &deq, int target)
{
    for (size_t i = 0; i < deq.size(); i++)
    {
        if (deq[i] ==  target)
            return (i);
    }
     return (deq.size());   
}
void PmergeMe::insertSmallDequee(std::deque <int> &deq, const std::deque<std::pair<int, int> > &pair)
{
    if (pair.size() <= 1)
        return ;
    std::vector<size_t> jacob = generateJacobsthal(pair.size());
    std::deque<bool> isInsert(pair.size(), false);
    isInsert[0] = true;
    
    for (size_t i = 1; i < jacob.size(); i++)
    {
        size_t current = jacob[i];
        size_t previous = jacob[i - 1];
        for (size_t j = current; (j > previous) && (j < pair.size()); j++)
        {
            if (!isInsert[j])
            {
                int small = pair[j].second;
                int large = pair[j].first;
                size_t largePos = findPosDequee(deq, large);
                size_t binPos = binarySearchDequee(deq, small, largePos);
                deq.insert(deq.begin() + binPos, small);
                isInsert[j] = true;
            }
        }
        
    }
}

void PmergeMe::insertInpairDequee(std::deque<int> &deq, int inpair)
{
    size_t pos = binarySearchDequee(deq, inpair, deq.size());
    deq.insert(deq.begin() + pos, inpair);  
}

void PmergeMe::fordJohnsonDequee(std::deque<int> &deq)
{
    if (deq.size() <= 1)
        return ;
    std::deque<std::pair<int, int> > pair;
    int inpair = 0;
    bool isinpair = false;
    findPairsDequee(deq, pair, inpair, isinpair);
    sortLargeDequee(pair);
     std::deque<int> deqMain;
     PushAElementDequee(pair, deqMain);
    insertSmallDequee(deqMain, pair);
    if (isinpair)
        insertInpairDequee(deqMain, inpair);
    deq = deqMain;    
}

void PmergeMe::sorte() 
{
    std::vector<int> original = _vector;
    std::deque<int> originalD = _deque;
    printContenairs("Before: ", original);
    clock_t startVector = clock();
    fordJohnsonVector(_vector);
    clock_t endVector = clock();
    double timeVector = (double)(endVector - startVector) / CLOCKS_PER_SEC * 1000000;

    clock_t startDeque = clock();
    fordJohnsonDequee(_deque);
    clock_t endDeque = clock();
    
    double timeDeque = (double)(endDeque - startDeque) / CLOCKS_PER_SEC * 1000000;
    printContenairs("After: ", _vector);
    
    std::cout << "Time to process a range of " << _vector.size() 
              << " elements with std::vector : " 
              << timeVector << " us" << std::endl;
              
    std::cout << "Time to process a range of " << _deque.size() 
              << " elements with std::deque : " 
              << timeDeque << " us" << std::endl;
}


PmergeMe::~PmergeMe()
{
}