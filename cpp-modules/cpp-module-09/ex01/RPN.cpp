/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/26 15:44:15 by gylim             #+#    #+#             */
/*   Updated: 2024/02/28 11:20:37 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"
#include <cctype>
#include <cstddef>
#include <cstdlib>
#include <stack>

std::stack<long> RPN::mStack = std::stack<long>();

bool RPN::isOperator(const char c)
{
    switch (c) {
    case '+':
    case '-':
    case '/':
    case '*':
        return true;
    }
    return false;
}

bool RPN::isToken(const char c)
{
    if (std::isdigit(c) || isOperator(c)) {
        return true;
    }
    return false;
}

bool RPN::tryOperate(const char token)
{
    if (mStack.size() < 2) {
        return false;
    }
    long res = 0;
    long rhs = mStack.top();
    mStack.pop();
    long lhs = mStack.top();
    mStack.pop();

    switch (token) {
    case '+':
        res = lhs + rhs;
        break;
    case '-':
        res = lhs - rhs;
        break;
    case '/':
        res = lhs / rhs;
        break;
    case '*':
        res = lhs * rhs;
        break;
    default:
        assert(false);
        break;
    }
    mStack.push(res);
    return true;
}

bool RPN::tryHandleToken(const char token)
{
    if (std::isdigit(token)) {
        mStack.push(token - '0');
        return true;
    }
    return tryOperate(token);
}

// Public

RPN::~RPN() {}

bool RPN::TryCalculate(long *const outResult, const std::string &expr)
{
    // assert(outResult != NULL);
    if (outResult == NULL) {
        return false;
    }
    bool bSuccess = true;
    size_t len = expr.size();
    for (size_t i = 0; i < len && bSuccess; ++i) {
        if (std::isspace(expr[i])) {
            continue;
        }
        if (i > 0 && !std::isspace(expr[i - 1])) {
            return false;
        }
        if (isToken(expr[i])) {
            bSuccess = tryHandleToken(expr[i]);
        } else {
            return false;
        }
    }
    if (!bSuccess || mStack.size() != 1) {
        while (!mStack.empty()) {
            mStack.pop();
        }
        return false;
    }
    *outResult = mStack.top();
    mStack.pop();
    return true;
}

// Private

RPN::RPN() {}

RPN::RPN(const RPN &other) { (void)other; }

RPN &RPN::operator=(const RPN &other)
{
    if (this == &other) {
        return *this;
    }
    return *this;
}
