/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Brain.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/19 08:09:04 by gylim             #+#    #+#             */
/*   Updated: 2023/11/19 09:42:20 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BRAIN_HPP
#define BRAIN_HPP

#include <string>

class Brain
{
public:
    Brain(void);
    Brain(const Brain &rhs);
    ~Brain(void);
    Brain &operator=(const Brain &rhs);
    void set_ideas(const std::string &idea, int n);
    void insert_ideas(const std::string &idea, int n);
    void print_ideas(void) const;
private:
    std::string ideas[100];
    int cursor;
};

#endif /* BRAIN_HPP */
