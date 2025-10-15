/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Point.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/11 17:29:28 by gylim             #+#    #+#             */
/*   Updated: 2023/11/11 17:51:58 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Point.hpp"

Point::Point(void)
: x(), y()
{
}

Point::Point(const float x_value, const float y_value)
: x(x_value), y(y_value)
{
}

Point::Point(const Point &rhs)
{
    *this = rhs;
}

Point &Point::operator=(const Point &rhs)
{
    if (this = &rhs)
        return (*this);
    this->x = rhs.x;
    this->y = rhs.y;
    return (*this);
}

Point::~Point()
{
}
