/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/29 11:47:00 by gylim             #+#    #+#             */
/*   Updated: 2024/03/10 21:46:51 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"
#include <algorithm>
#include <cassert>
#include <cctype>
#include <climits>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <iostream>
#include <vector>

static bool IsValidNum(const char *num)
{
    size_t len = std::strlen(num);
    for (size_t i = 0; i < len; ++i) {
        if (!std::isdigit(num[i])) {
            return false;
        }
    }
    return true;
}

static bool GetInput(const int argc, const char *const *argv,
                     std::vector<int> &inputVec, std::list<int> &inputList)
{
    for (int i = 1; i < argc; ++i) {
        if (!IsValidNum(argv[i])) {
            return false;
        }
        long num = std::atol(argv[i]);
        if (num == 0) {
            return false;
        }
        if (num > INT_MAX) {
            return false;
        }
        if (std::find(inputVec.begin(), inputVec.end(),
                      static_cast<int>(num)) != inputVec.end()) {
            return false;
        }
        inputVec.push_back(num);
        inputList.push_back(num);
    }
    return true;
}

template <typename T>
void print(T con)
{
    for (typename T::iterator it = con.begin(); it != con.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
}

static void TestVector(const std::vector<int> &input)
{
    const std::clock_t start = std::clock();
    std::vector<int> vec = input;
    PmergeMe::SortVector(vec);
    const std::clock_t end = std::clock();
    assert(input.size() == vec.size());
    // C++11
    /*for debug */ assert(std::is_sorted(vec.begin(), vec.end()));
    std::cout << "Sorted: ";
    print(vec);
    std::cout << "Time to process a range of " << input.size()
              << " elements with `std::vector`: "
              << 1000.0 * (end - start) / CLOCKS_PER_SEC << " ms" << std::endl;
}

static void TestList(const std::list<int> &input)
{
    const std::clock_t start = std::clock();
    std::list<int> list = input;
    PmergeMe::SortList(list);
    const std::clock_t end = std::clock();
    assert(input.size() == list.size());
    // C++11
    /*for debug */ assert(std::is_sorted(list.begin(), list.end()));
    //std::cout << "Sorted: ";
    // print(list);
    std::cout << "Time to process a range of " << input.size()
              << " elements with `std::list`: "
              << 1000.0 * (end - start) / CLOCKS_PER_SEC << " ms" << std::endl;
}

int main(int argc, char *argv[])
{
    std::vector<int> inputVec;
    std::list<int> inputList;
    if (argc < 2) {
        std::cout << "Usage: ./PmergeMe <positive integer sequence>"
                  << std::endl;
        return EXIT_SUCCESS;
    }
    if (!GetInput(argc, argv, inputVec, inputList)) {
        std::cout << "Error" << std::endl;
        return EXIT_SUCCESS;
    }

    std::cout << "Before: ";
    print(inputVec);
    TestVector(inputVec);
    TestList(inputList);

    return EXIT_SUCCESS;
}
