/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Brain.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/19 08:13:25 by gylim             #+#    #+#             */
/*   Updated: 2023/11/19 16:24:48 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "Brain.hpp"

Brain::Brain(void)
: cursor(0)
{
    std::cout << "Brain default constructor called" << std::endl;
}

Brain::Brain(const Brain &rhs)
: cursor(rhs.cursor)
{
    std::cout << "Brain copy constructor called" << std::endl;
    for (int i = 0; i < cursor; ++i)
        this->ideas[i] = rhs.ideas[i];
}

Brain::~Brain(void)
{
    std::cout << "Brain destructor called" << std::endl;
}

Brain &Brain::operator=(const Brain &rhs)
{
    std::cout << "Brain assignment operator called" << std::endl;
    if (this == &rhs)
        return (*this);
    this->cursor = rhs.cursor;
    for (int i = 0; i < cursor; ++i)
        this->ideas[i] = rhs.ideas[i];
    return (*this);
}

void Brain::set_ideas(const std::string &idea, int n)
{
    if (n > 100)
    {
        std::cout << "out of range!";
        return;
    }
    for (int i = 0; i < n; ++i)
        this->ideas[i] = idea;
    this->cursor = n;
}

void Brain::insert_ideas(const std::string &idea, int n)
{
    if (n > cursor || n < 0 || n >= 100)
    {
        std::cout << "out of range!";
    }
    else if (n == cursor)
    {
        ideas[n] = idea;
        ++cursor;
    }
    else
    {
        ideas[n] = idea;
    }
}

void Brain::print_ideas(void) const
{
    for (int i = 0; i < cursor; ++i)
    {
        std::cout << ideas[i] << std::endl;
    }
}
