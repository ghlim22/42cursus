/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Span.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/25 13:54:16 by gylim             #+#    #+#             */
/*   Updated: 2024/02/26 12:45:02 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Span.hpp"
#include <algorithm>
#include <numeric>
#include <vector>

// Public

Span::Span(const unsigned int n)
    : mCapacity(n)
    , mSet()
{
}

Span::Span(const Span &other)
    : mCapacity(other.mCapacity)
    , mSet(other.mSet){}

Span::~Span(){}

Span &Span::operator=(const Span &other)
{
    if (this == &other) {
        return *this;
    }

    mCapacity = other.mCapacity;
    mSet = other.mSet;

    return *this;
}

void Span::addNumber(const int value)
{
    if (mSet.size() == mCapacity) {
        throw FullSpanException();
    }

    mSet.insert(value);
}

long Span::shortestSpan() const
{
    if (mSet.empty()) {
        throw EmptySpanException();
    }
    if (mSet.size() == 1) {
        throw OneSpanException();
    }

    std::vector<long> v(mSet.size());
    std::adjacent_difference(mSet.begin(), mSet.end(), v.begin());
    
    return (*std::min_element(v.begin() + 1, v.end()));
}

long Span::longestSpan() const
{
    if (mSet.empty()) {
        throw EmptySpanException();
    }
    if (mSet.size() == 1) {
        throw OneSpanException();
    }

    return (*--mSet.end() - *mSet.begin());
}

const char *Span::FullSpanException::what() const throw()
{
    return "Exceeding capacity";
}

const char *Span::EmptySpanException::what() const throw()
{
    return "Span is empty";
}

const char *Span::OneSpanException::what() const throw()
{
    return "Span has only one element";
}

// Private

Span::Span()
    : mCapacity(0)
    , mSet()
{
}
