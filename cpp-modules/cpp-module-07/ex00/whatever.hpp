/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   whatever.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/17 20:42:00 by gylim             #+#    #+#             */
/*   Updated: 2024/02/17 22:18:53 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef WHATEVER_HPP
#define WHATEVER_HPP

template <typename T>
void swap(T &x, T &y)
{
    T tmp = x;
    x = y;
    y = tmp;
}

template <typename T>
const T &min(const T &x, const T &y)
{
    if (x < y) {
        return x;
    }
    return y;
}

template <typename T>
const T &max(const T &x, const T &y)
{
    if (x > y) {
        return x;
    }
    return y;
}

#endif /* WHATEVER_HPP*/
