/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/25 13:53:57 by gylim             #+#    #+#             */
/*   Updated: 2024/02/26 12:06:25 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Span.hpp"
#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <ctime>
#include <exception>
#include <iostream>
#include <numeric>
#include <vector>

#define TEST_SIZE (10000)

int main(void)
{
    std::vector<int> v1;

    std::srand(std::time(NULL));
    for (int i = 0; i < TEST_SIZE; ++i) {
        v1.push_back(std::rand());
    }

    std::sort(v1.begin(), v1.end());
    std::vector<int> v2 = v1;

    {
        // exceeding capacity

        Span s1(100);
        try {
            for (int i = 0; i < TEST_SIZE; ++i) {
                s1.addNumber(v1[i]);
            }
        } catch (const std::exception &e) {
            std::cout << e.what() << std::endl;
        }
    }
    {
        // exceeding capacity

        Span s1(100);
        try {
            s1.addManyNumbers(v1.begin(), v1.end());
        } catch (const std::exception &e) {
            std::cout << e.what() << std::endl;
        }
    }
    {
        // If span is empty

        Span s1(10);
        try {
            std::cout << s1.shortestSpan() << std::endl;
        } catch (const std::exception &e) {
            std::cout << e.what() << std::endl;
        }
        try {
            std::cout << s1.longestSpan() << std::endl;
        } catch (const std::exception &e) {
            std::cout << e.what() << std::endl;
        }
    }
    {
        // If span contains a single element

        Span s1(10);
        s1.addNumber(42);
        try {
            std::cout << s1.shortestSpan() << std::endl;
        } catch (const std::exception &e) {
            std::cout << e.what() << std::endl;
        }
        try {
            std::cout << s1.longestSpan() << std::endl;
        } catch (const std::exception &e) {
            std::cout << e.what() << std::endl;
        }
    }
    {
        Span s1(TEST_SIZE);
        s1.addManyNumbers(v1.begin(), v1.end());

        const int longestSpanVector = *--v1.end() - *v1.begin();
        const int longestSpan = s1.longestSpan();

        assert(longestSpanVector == longestSpan);

        std::adjacent_difference(v1.begin(), v1.end(), v1.begin());
        const int shortestSpanVector =
            *std::min_element(v1.begin() + 1, v1.end());
        const int shortestSpan = s1.shortestSpan();

        assert(shortestSpanVector == shortestSpan);
    }
    {
        Span s1(TEST_SIZE);
        for (int i = 0; i < TEST_SIZE; ++i) {
            s1.addNumber(v2[i]);
        }

        const int longestSpanVector = *--v2.end() - *v2.begin();
        const int longestSpan = s1.longestSpan();

        assert(longestSpanVector == longestSpan);

        std::adjacent_difference(v2.begin(), v2.end(), v2.begin());
        const int shortestSpanVector =
            *std::min_element(v2.begin() + 1, v2.end());
        const int shortestSpan = s1.shortestSpan();

        assert(shortestSpanVector == shortestSpan);
    }
    {
        Span sp = Span(5);
        sp.addNumber(6);
        sp.addNumber(3);
        sp.addNumber(17);
        sp.addNumber(9);
        sp.addNumber(11);
        assert(sp.shortestSpan() == 2);
        assert(sp.longestSpan() == 14);
    }
    {
        Span sp = Span(10);
        sp.addNumber(4);
        sp.addNumber(-4);
        assert(sp.shortestSpan() == 8);
        assert(sp.longestSpan() == 8);
    }
    {
        Span sp = Span(10);
        sp.addNumber(17);
        sp.addNumber(17);
        sp.addNumber(-38);
        sp.addNumber(100);
        sp.addNumber(42);
        assert(sp.shortestSpan() == 0);
        assert(sp.longestSpan() == 138);
    }
    {
        Span sp = Span(10);
        sp.addNumber(-7);
        sp.addNumber(-42);
        assert(sp.shortestSpan() == 35);
        assert(sp.longestSpan() == 35);
        sp.addNumber(0);
        assert(sp.shortestSpan() == 7);
        assert(sp.longestSpan() == 42); 
    }

    return (EXIT_SUCCESS);
}
