/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Span.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/25 13:54:07 by gylim             #+#    #+#             */
/*   Updated: 2024/02/26 10:54:08 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#ifndef SPAN_HPP
#define SPAN_HPP

#include <exception>
#include <iterator>
#include <set>

class Span
{
  public:
    Span(const unsigned int n);
    Span(const Span &other);

    ~Span();

    Span &operator=(const Span &other);

    void addNumber(const int value);
    template <class InputIt> void addManyNumbers(InputIt first, InputIt last)
    {
        if (std::distance(first, last) + mSet.size() > mCapacity) {
            throw FullSpanException();
        }
        mSet.insert(first, last);
    }
    long shortestSpan() const;
    long longestSpan() const;

    class FullSpanException : public std::exception
    {
      public:
        virtual const char *what() const throw();
    };

    class EmptySpanException : public std::exception
    {
      public:
        virtual const char *what() const throw();
    };

    class OneSpanException : public std::exception
    {
      public:
        virtual const char *what() const throw();
    };

  private:
    Span();

  private:
    unsigned int mCapacity;
    std::multiset<long> mSet;
};

#endif /* SPAN_HPP */
