/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   iter.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/17 20:55:02 by gylim             #+#    #+#             */
/*   Updated: 2024/02/19 15:18:38 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef ITER_HPP
#define ITER_HPP

#include <cstddef>
#include <iostream>

template <typename T>
void iter(T *array, const size_t size, void (*f)(T &))
{
    for (size_t i = 0; i < size; ++i) {
        f(array[i]);
    }
}

template <typename T>
void iter(const T *array, const size_t size, void (*f)(const T &))
{
    for (size_t i = 0; i < size; ++i) {
        f(array[i]);
    }
}

template <typename T>
void plusOne(T &param)
{
    ++param;
}

template <typename T>
void printElement(const T &param)
{
    std::cout << param << std::endl;
}

#endif /* ITER_HPP */
