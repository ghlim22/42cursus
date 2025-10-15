/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   DateUtils.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/28 16:29:28 by gylim             #+#    #+#             */
/*   Updated: 2024/02/28 16:35:11 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <ctime>
#include <string>

static inline bool isLeapYear(const int year)
{
    return (year % 4 == 0) ^ (year % 100 == 0) ^ (year % 400 == 0);
}

static bool checkDayOfMonth(const struct tm *const timeData)
{
    const int year = timeData->tm_year + 1900;
    const int month = timeData->tm_mon + 1;
    const int mday = timeData->tm_mday;

    if (mday <= 0 || mday > 31) {
        return false;
    }
    if (month == 2) {
        return (isLeapYear(year) ? (mday <= 29) : (mday <= 28));
    } else if (month <= 7) {
        if (month % 2 == 0) {
            return mday <= 30;
        } else {
            return mday <= 31;
        }
    } else {
        if (month % 2 == 1) {
            return mday <= 30;
        } else {
            return mday <= 31;
        }
    }
}

bool isDateValid(const std::string &date, struct tm *timeData)
{
    char *ptr = NULL;

    if ((ptr = strptime(date.c_str(), "%Y-%m-%d", timeData)) == NULL) {
        return false;
    }
    return checkDayOfMonth(timeData);
}

time_t stringToTime(const std::string &date)
{
    struct tm timeData;

    std::memset(&timeData, 0, sizeof(timeData));
    if (!isDateValid(date, &timeData)) {
        return -1;
    }
    return std::mktime(&timeData);
}
