/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   easyfind.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 15:56:32 by gylim             #+#    #+#             */
/*   Updated: 2024/02/24 20:48:14gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef EASYFIND_HPP
#define EASYFIND_HPP

#include <algorithm>

/*
 * Precondition:
 * T must be a sequence containter that contains integral data.
 *
 * Return value:
 * The first iterator satisfying the condition (*it == value) or end()
 * if there's no such iterator.
 */
template <typename T>
typename T::iterator easyfind(T &con, const typename T::value_type value)
{
    return std::find(con.begin(), con.end(), value);
}

#endif /* EASYFIND_HPP */
