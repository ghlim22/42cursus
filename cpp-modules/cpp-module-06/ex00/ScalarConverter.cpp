/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/14 18:13:11 by gylim             #+#    #+#             */
/*   Updated: 2024/02/14 18:47:23 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"
#include <cassert>
#include <cctype>
#include <cerrno>
#include <cfloat>
#include <climits>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <ios>
#include <iostream>
#include <math.h>
#include <string>

#define CHAR_OVERFLOW(x) ((x) > CHAR_MAX || (x) < CHAR_MIN)
#define INT_OVERFLOW(x) ((x) > INT_MAX || (x) < INT_MIN)
#define FLT_OVERFLOW(x) ((x) > FLT_MAX || (x) < -FLT_MAX)

typedef enum eValueType {
    E_TYPE_INVALID,
    E_TYPE_CHAR,
    E_TYPE_INT,
    E_TYPE_FLOAT,
    E_TYPE_DOUBLE
} vtype_t;

// Functions

static vtype_t detectNumericType(const std::string &str)
{
    int f_cnt = 0;
    int point_cnt = 0;
    size_t i = 0;

    size_t size = str.size();
    if (str == "nan" || str == "+nan" || str == "-nan" || str == "inf" ||
        str == "+inf" || str == "-inf") {
        return E_TYPE_DOUBLE;
    } else if (str == "nanf" || str == "+nanf" || str == "-nanf" ||
               str == "inff" || str == "+inff" || str == "-inff") {
        return E_TYPE_FLOAT;
    }
    if (str[i] == '+' || str[i] == '-') {
        ++i;
    }
    for (; i < size; ++i) {
        switch (str[i]) {
        case 'f':
            if (++f_cnt > 1) {
                return E_TYPE_INVALID;
            }
            break;
        case '.':
            if (++point_cnt > 1) {
                return E_TYPE_INVALID;
            }
            break;
        default:
            if (!std::isdigit(str[i])) {
                return E_TYPE_INVALID;
            }
            break;
        }
    }
    if (f_cnt == 0) {
        if (point_cnt == 1) {
            return E_TYPE_DOUBLE;
        }
        return E_TYPE_INT;
    }
    if (point_cnt == 1) {
        return E_TYPE_FLOAT;
    }
    return E_TYPE_INVALID;
}

static vtype_t detectType(const std::string &str)
{
    if (str.empty()) {
        return E_TYPE_INVALID;
    }
    if (str.size() == 1) {
        if (std::isdigit(str.c_str()[0])) {
            return E_TYPE_INT;
        }
        if (std::isprint(str.c_str()[0])) {
            return E_TYPE_CHAR;
        }
        return E_TYPE_INVALID;
    }
    return detectNumericType(str);
}

static void printChar(char c, bool bImpossible)
{
    std::cout << "char: ";
    if (bImpossible) {
        std::cout << "impossible";
    } else if (std::isprint(c)) {
        std::cout << '\'' << c << '\'';
    } else {
        std::cout << "non displayable";
    }
    std::cout << std::endl;
}

static void printInt(int i, bool bImpossible)
{
    std::cout << "int: ";
    if (bImpossible) {
        std::cout << "impossible";
    } else {
        std::cout << i;
    }
    std::cout << std::endl;
}

static void printFloat(float f, bool bImpossible)
{
    std::cout << "float: ";
    if (bImpossible) {
        std::cout << "impossible";
    } else {
        std::cout << std::showpoint << f << "f";
    }
    std::cout << std::endl;
}

static void printDouble(double d, bool bImpossible)
{
    std::cout << "double: ";
    if (bImpossible) {
        std::cout << "impossible";
    } else {
        std::cout << std::showpoint << d;
    }
    std::cout << std::endl;
}

static void convertFromChar(const std::string &str)
{
    char val = str[0];
    printChar(val, false);
    printInt(static_cast<int>(val), false);
    printFloat(static_cast<float>(val), false);
    printDouble(static_cast<double>(val), false);
}

static void convertFromInt(const std::string &str)
{
    bool bImpossible = false;
    char *endPtr = NULL;
    errno = 0;
    long l = std::strtol(str.c_str(), &endPtr, 10);
    if (*endPtr != '\0' || errno == ERANGE || INT_OVERFLOW(l)) {
        bImpossible = true;
    }
    int val = static_cast<int>(l);
    printChar(static_cast<char>(val), bImpossible || CHAR_OVERFLOW(val));
    printInt(val, bImpossible);
    printFloat(static_cast<float>(val), bImpossible);
    printDouble(static_cast<double>(val), bImpossible);
}

static void convertFromFloat(const std::string &str)
{
    bool bImpossible = false;
    char *endPtr = NULL;
    errno = 0;
    double d = std::strtod(str.c_str(), &endPtr);
    if (*endPtr != 'f' || errno == ERANGE || (!isinf(d) && FLT_OVERFLOW(d))) {
        bImpossible = true;
    }
    float val = static_cast<float>(d);
    bool bCharImpossible = bImpossible || !isfinite(val) || CHAR_OVERFLOW(val);
    bool bIntImpossible = bImpossible || !isfinite(val) || INT_OVERFLOW(val);
    printChar(static_cast<char>(val), bCharImpossible);
    printInt(static_cast<int>(val), bIntImpossible);
    printFloat(val, bImpossible);
    printDouble(static_cast<double>(val), bImpossible);
}

static void convertFromDouble(const std::string &str)
{
    bool bImpossible = false;
    char *endPtr = NULL;
    errno = 0;
    double val = std::strtod(str.c_str(), &endPtr);
    if (*endPtr != '\0' || errno == ERANGE) {
        bImpossible = true;
    }
    bool bCharImpossible = bImpossible || !isfinite(val) || CHAR_OVERFLOW(val);
    bool bIntImpossible = bImpossible || !isfinite(val) || INT_OVERFLOW(val);
    printChar(static_cast<char>(val), bCharImpossible);
    printInt(static_cast<int>(val), bIntImpossible);
    printFloat(static_cast<float>(val),
               bImpossible || (!isinf(val) && FLT_OVERFLOW(val)));
    printDouble(val, bImpossible);
}

// Public

// Destructor
ScalarConverter::~ScalarConverter() {}

// Methods

void ScalarConverter::convert(const std::string &str)
{
    vtype_t type = detectType(str);
    switch (type) {
    case E_TYPE_CHAR:
        convertFromChar(str);
        break;
    case E_TYPE_INT:
        convertFromInt(str);
        break;
    case E_TYPE_FLOAT:
        convertFromFloat(str);
        break;
    case E_TYPE_DOUBLE:
        convertFromDouble(str);
        break;
    case E_TYPE_INVALID:
        std::cout << "enter a valid representation" << std::endl;
        break;
    default:
        assert(false);
        break;
    }
}

// Private

// Constructors
ScalarConverter::ScalarConverter() {}

ScalarConverter::ScalarConverter(const ScalarConverter &copy) { (void)copy; }

// Operators
ScalarConverter &ScalarConverter::operator=(const ScalarConverter &assign)
{
    (void)assign;
    return *this;
}
