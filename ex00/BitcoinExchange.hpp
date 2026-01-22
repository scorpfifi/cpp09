/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vmpianim <vmpianim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 11:12:01 by vmpianim          #+#    #+#             */
/*   Updated: 2026/01/12 13:15:19 by vmpianim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

#include <fstream>
#include <iostream>
#include <sstream>
#include <limits>
#include <map>
#include <iomanip>
class BitcoinExchange
{
private:
    std::map<std::string, double> _database;
public:
    BitcoinExchange(/* args */);
    BitcoinExchange(const BitcoinExchange& copy);
    BitcoinExchange &operator=(const BitcoinExchange& assign);
    bool isValideDate(const std::string &date) const;
    bool isValideValue(double value) const;
    double convertStringInDouble(const std::string &strdValue) const;
    bool loadDataBase(const std::string & filename);
    std::string trimSpace(const std::string& str) const;
    double getExchangeRate(const std::string &date) const;
    void loadInputFile(const std::string &fileName);
    ~BitcoinExchange();
};



#endif