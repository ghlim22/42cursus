/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/27 14:10:01 by gylim             #+#    #+#             */
/*   Updated: 2024/02/27 20:22:38by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"
#include <cerrno>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <iostream>

bool isDateValid(const std::string &date, struct tm *timeData);
time_t stringToTime(const std::string &date);

std::map<time_t, double> BitcoinExchange::mPriceData =
    std::map<time_t, double>();

// Public

void BitcoinExchange::Execute(const char *path)
{
    if (!getPriceData("data.csv")) {
        return;
    }
    processInput(path);
}

// Private

void BitcoinExchange::printPriceData()
{
    std::map<time_t, double>::iterator it;

    for (it = mPriceData.begin(); it != mPriceData.end(); ++it) {
        std::cout << it->first << ", " << it->second << std::endl;
    }
}

void BitcoinExchange::readDB(std::ifstream &inputFS)
{
    std::string line;

    while (std::getline(inputFS, line)) {
        size_t pos = line.find(',');
        if (pos == std::string::npos) {
            continue;
        }
        std::string date = line.substr(0, pos);
        std::string price = line.substr(pos + 1);
        time_t timeVal = stringToTime(date);
        if (timeVal == -1) {
            continue;
        }
        mPriceData[timeVal] = std::strtod(price.c_str(), NULL);
    }
}

bool BitcoinExchange::getPriceData(const char *path)
{
    std::ifstream inputFS(path);

    if (!inputFS.is_open()) {
        std::cout << "Error: DB open error" << std::endl;
        return false;
    }
    readDB(inputFS);
    inputFS.close();
    return true;
}

bool BitcoinExchange::tryParseInput(time_t *outTime, double *outAmount,
                                    const std::string &line)
{
    // null check
    assert(outTime != NULL);
    assert(outAmount != NULL);

    size_t pos = 0;
    if ((pos = line.find('|')) == std::string::npos) {
        std::cout << "Error: bad input => " << line << std::endl;
        return false;
    }

    std::string date = line.substr(0, pos);
    std::string amount = line.substr(pos + 1);

    if ((*outTime = stringToTime(date)) == -1) {
        std::cout << "Error: bad input => " << date << std::endl;
        return false;
    }
    if (*outTime < mPriceData.begin()->first) {
        std::cout << "Error: no price data prior to the given date => " << date
                  << std::endl;
        return false;
    }

    errno = 0;
    char *endPtr = NULL;
    *outAmount = std::strtod(amount.c_str(), &endPtr);

    if (*endPtr != '\0') {
        std::cout << "Error: bad input => " << amount << std::endl;
    } else if (errno == ERANGE) {
        std::cout << "Error: out of range => " << amount << std::endl;
    } else if (*outAmount < 0) {
        std::cout << "Error: not a positive number => " << amount << std::endl;
    } else if (*outAmount > 1000) {
        std::cout << "Error: too large a number => " << amount << std::endl;
    } else {
        return true;
    }

    return false;
}
double BitcoinExchange::getPriceOnGivenDate(const time_t time)
{
    std::map<time_t, double>::iterator it = mPriceData.upper_bound(time);
    return (--it)->second;
}

void BitcoinExchange::printResult(const time_t time, const double amount)
{
    char buf[80];
    double price = getPriceOnGivenDate(time);
    double res = amount * price;
    struct tm *timeInfo = localtime(&time);
    strftime(buf, sizeof(buf), "%Y-%m-%d", timeInfo);
    std::cout << buf << " => " << amount << " = " << res << std::endl;
}

bool BitcoinExchange::readInput(std::ifstream &inputFS)
{
    std::string line;
    time_t dateValue;
    double amountValue;

    std::getline(inputFS, line);
    while (!inputFS.eof()) {
        std::getline(inputFS, line);
        if (inputFS.fail()) {
            std::cout << "Error: input read error" << std::endl;
            return false;
        }
        if (!tryParseInput(&dateValue, &amountValue, line)) {
            continue;
        }
        printResult(dateValue, amountValue);
    }
    return true;
}

bool BitcoinExchange::processInput(const char *path)
{
    std::ifstream inputFS(path);

    if (!inputFS.is_open()) {
        std::cout << "Error: input file open error" << std::endl;
        return false;
    }
    readInput(inputFS);
    inputFS.close();
    return true;
}

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) { (void)other; }

BitcoinExchange::~BitcoinExchange() {}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
    if (this == &other) {
        return *this;
    }
    return *this;
}
