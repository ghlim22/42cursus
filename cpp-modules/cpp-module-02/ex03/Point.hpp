/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Point.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/11 16:15:36 by gylim             #+#    #+#             */
/*   Updated: 2023/11/11 17:51:59 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef POINT_HPP

#include "Fixed.hpp"

class Point
{
public:
    Point(void);
    Point(const float x_value, const float y_value);
    Point(const Point &rhs);
    ~Point(void);
    Point &operator=(const Point &rhs);

private:
    Fixed x;
    Fixed y;
};


#endif POINT_HPP /* POINT_HPP */
