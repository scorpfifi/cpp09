/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vmpianim <vmpianim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 11:12:08 by vmpianim          #+#    #+#             */
/*   Updated: 2026/01/12 14:28:01 by vmpianim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"
#include <cctype>

BitcoinExchange::BitcoinExchange(/* args */)
{
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &copy) : _database(copy._database)
{
}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &assign)
{
    if (this != &assign)
    {
        _database = assign._database;
    }
    return *this;
}

bool BitcoinExchange::isValideDate(const std::string &date) const
{
    size_t p1 = date.find('-');
    if (p1 == std::string::npos)
        return false;
    size_t p2 = date.find('-', p1 + 1);
    if (p2 == std::string::npos)
        return false;

    std::string ys = date.substr(0, p1);
    std::string ms = date.substr(p1 + 1, p2 - p1 - 1);
    std::string ds = date.substr(p2 + 1);

    if (ys.empty() || ms.empty() || ds.empty())
        return false;
    if (ys.length() < 3 || ys.length() > 4)
        return false;
    if (ms.length() > 2 || ds.length() > 2)
        return false;

    for (size_t i = 0; i < ys.length(); ++i)
        if (!isdigit(static_cast<unsigned char>(ys[i])))
            return false;
    for (size_t i = 0; i < ms.length(); ++i)
        if (!isdigit(static_cast<unsigned char>(ms[i])))
            return false;
    for (size_t i = 0; i < ds.length(); ++i)
        if (!isdigit(static_cast<unsigned char>(ds[i])))
            return false;

    int year, month, day;
    std::istringstream yss(ys);
    std::istringstream mss(ms);
    std::istringstream dss(ds);
    yss >> year;
    mss >> month;
    dss >> day;

    if (month < 1 || month > 12)
        return false;
    if (day < 1 || day > 31)
        return false;
    if (month == 2 && day > 29)
        return false;
    if ((month == 4 || month == 6 || month == 9 || month == 11) && day > 30)
        return false;
    return true;
}

bool BitcoinExchange::isValideValue(double value) const
{
    if (value < 0 || value >= 1000)
        return false;
    return true;
}

double BitcoinExchange::convertStringInDouble(const std::string &strdValue) const
{
    std::istringstream Dstrem(strdValue);
    double value;

    Dstrem >> value;
    if (Dstrem.fail() || !Dstrem.eof())
        return (-1);
    return (value);
}

std::string BitcoinExchange::trimSpace(const std::string &str) const
{
    size_t start = 0;
    size_t end = str.length();

    while (start < end && (str[start] == ' ' || str[start] == '\t'))
        start++;
    while (end > start && (str[end - 1] == ' ' || str[end - 1] == '\t'))
        end--;

    return str.substr(start, end - start);
}

bool BitcoinExchange::loadDataBase(const std::string &filename)
{
    std::ifstream file(filename.c_str());

    if (!file.is_open())
    {
        std::cout << "ERROR: Could not open database file." << std::endl;
        return false;
    }

    std::string line;
    std::getline(file, line);
    if (line.empty())
    {
        std::cout << "ERROR : File Input is empty" << std::endl;
        return false;
    }
    if (line.compare("date,exchange_rate"))
    {
        std::cout << "ERROR : Bad Header" << std::endl;
        return false;
    }
    while (std::getline(file, line))
    {
        size_t pos = line.find(',');
        if (pos == std::string::npos)
            continue;
        std::string date = trimSpace(line.substr(0, pos));
        std::string valueStr = trimSpace(line.substr(pos + 1));
        double value = convertStringInDouble(valueStr);
        if (value >= 0)
            _database[date] = value;
    }
    file.close();
    return true;
}

double BitcoinExchange::getExchangeRate(const std::string &date) const
{
    if (_database.empty())
        return -1;

    size_t p = date.find('-');
    if (p == std::string::npos || p != 4)
        return -1;

    std::map<std::string, double>::const_iterator it = _database.lower_bound(date);
    if (it == _database.end() || it->first != date)
    {
        if (it == _database.begin())
            return -1;
        --it;
    }
    return (it->second);
}


void BitcoinExchange::loadInputFile(const std::string &fileName)
{
    std::ifstream file(fileName.c_str());
    if (!file.is_open())
    {
        std::cout << "Error: could not open file." << std::endl;
        return;
    }
    std::string line;
    std::getline(file, line);
    if (line.empty())
    {
        std::cout << "ERROR : File Input is empty" << std::endl;
        return;
    }
    if (line != "date | value")
    {
        std::cout << "ERROR : Bad Header" << std::endl;
        return;
    }
    while (std::getline(file, line))
    {
        size_t pos = line.find(" | ");

        if (pos == std::string::npos)
        {
            std::cout << "Error: bad input => " << line << std::endl;
            continue;
        }

        std::string date = line.substr(0, pos);
        std::string valueStr = line.substr(pos + 3);
        if (date.find(' ') != std::string::npos || date.find('\t') != std::string::npos ||
            valueStr.find(' ') != std::string::npos || valueStr.find('\t') != std::string::npos)
        {
            std::cout << "Error: bad input => " << line << std::endl;
            continue;
        }

        if (!isValideDate(date))
        {
            std::cout << "Error: bad input => " << date << std::endl;
            continue;
        }
        double value = convertStringInDouble(valueStr);

        if (value < 0)
        {
            std::cout << "Error: not a positive number." << std::endl;
            continue;
        }

        if (!isValideValue(value))
        {
            std::cout << "Error: too large a number." << std::endl;
            continue;
        }
        double rate = getExchangeRate(date);
        if (rate < 0)
        {
            std::cout << "Error: no exchange rate available for this date." << std::endl;
            continue;
        }

        std::cout << date << " => " << value << " = " << (value * rate) << std::endl;
    }

    file.close();
}

BitcoinExchange::~BitcoinExchange()
{
}