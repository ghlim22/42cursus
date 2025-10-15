/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   FragTrap.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/14 19:25:45 by gylim             #+#    #+#             */
/*   Updated: 2023/11/14 20:00:17 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRAG_TRAP_HPP
#define FRAG_TRAP_HPP

#include <string>
#include "ClapTrap.hpp"

class FragTrap : public ClapTrap
{
public:
    /* Constructors */
    FragTrap(const std::string &name);
    FragTrap(const FragTrap &rhs);

    /* Destructor */
    ~FragTrap(void);

    /* Overloaded operator */
    FragTrap &operator=(const FragTrap &rhs);

    /* Functions */
    void highFivesGuys(void) const;
private:
    FragTrap(void);
};

#endif /* FRAG_TRAP_HPP */
