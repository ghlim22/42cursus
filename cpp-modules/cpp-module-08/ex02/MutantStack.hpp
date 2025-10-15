/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   MutantStack.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/25 18:33:42 by gylim             #+#    #+#             */
/*   Updated: 2024/02/25 21:39:33y gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#ifndef MUTANT_STACK_HPP
#define MUTANT_STACK_HPP

#include <stack>

template <class T, class Container = std::deque<T> >
class MutantStack : public std::stack<T, Container>
{
  public:
    /* Member types */
    typedef typename std::stack<T, Container> stack_t;
    typedef typename stack_t::container_type container_type;
    typedef typename container_type::iterator iterator;
    typedef typename container_type::const_iterator const_iterator;
    typedef typename container_type::reverse_iterator reverse_iterator;
    typedef
        typename container_type::const_reverse_iterator const_reverse_iterator;

    /* Constructor */
    explicit MutantStack<T, Container>(const Container &cont = Container())
        : stack_t(cont){};

    MutantStack<T, Container>(const MutantStack<T, Container> &other)
        : stack_t(other){};

    /* Destructor */
    ~MutantStack<T, Container>(){};

    /* Operator */
    MutantStack<T, Container> &operator=(const MutantStack<T, Container> &other)
    {
        if (this == &other) {
            return *this;
        }
        stack_t::operator=(other);
        return *this;
    }

    /* Iterators */
    iterator begin() { return stack_t::c.begin(); }
    const_iterator begin() const { return stack_t::c.begin(); }

    iterator end() { return stack_t::c.end(); }
    const_iterator end() const { return stack_t::c.end(); }

    reverse_iterator rbegin() { return stack_t::c.rbegin(); }
    const_reverse_iterator rbegin() const { return stack_t::c.rbegin(); }

    reverse_iterator rend() { return stack_t::c.rend(); }
    const_reverse_iterator rend() const { return stack_t::c.rend(); }
};

#endif /* MUTANT_STACK_HPP */
