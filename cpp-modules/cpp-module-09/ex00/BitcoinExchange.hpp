/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/27 14:09:53 by gylim             #+#    #+#             */
/*   Updated: 2024/02/27 17:24:58y gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef BITCOIN_EXCHANGE_HPP
#define BITCOIN_EXCHANGE_HPP

#include <ctime>
#include <fstream>
#include <map>

class BitcoinExchange
{
  public:
    static void Execute(const char *path);

  private:
    typedef enum eStatus {
        E_STATUS_SUCCESS,
        E_STATUS_READ_ERR,
        E_STATUS_DATE_ERR
    } e_status_t;

    BitcoinExchange();
    BitcoinExchange(const BitcoinExchange &other);
    ~BitcoinExchange();
    BitcoinExchange &operator=(const BitcoinExchange &other);

    static bool getPriceData(const char *path);
    // static bool getAmountData(const std::string &path);
    static void printPriceData();
    static void readDB(std::ifstream &inputFS);
    static bool processInput(const char *path);
    static bool readInput(std::ifstream &inputFS);
    static bool tryParseInput(time_t *outTime, double *outAmount,
                              const std::string &line);
    static void printResult(const time_t time, const double amount);
    static double getPriceOnGivenDate(const time_t time);

  private:
    static std::map<time_t, double> mPriceData;
};

#endif /* BITCOIN_EXCHANGE_HPP */
