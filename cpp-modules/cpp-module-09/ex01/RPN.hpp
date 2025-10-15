/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/26 15:43:28 by gylim             #+#    #+#             */
/*   Updated: 2024/02/27 12:56:55 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef RPN_HPP
#define RPN_HPP

#include <stack>
#include <string>

class RPN
{
  public:
    // Destructor
    ~RPN();

    // Functions
    static bool TryCalculate(long *const outResult, const std::string &expr);

  private:
    // Constructors
    RPN();
    RPN(const RPN &other);
    // Operator
    RPN &operator=(const RPN &other);
    // Functions
    static bool tryHandleToken(const char token);
    static bool tryOperate(const char token);
    static bool isOperator(const char c);
    static bool isToken(const char c);

  private:
    static std::stack<long> mStack;
};

#endif /* RPN_HPP */
