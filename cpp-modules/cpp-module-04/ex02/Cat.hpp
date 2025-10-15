/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Cat.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/18 20:12:04 by gylim             #+#    #+#             */
/*   Updated: 2023/11/19 09:19:13 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CAT_HPP
#define CAT_HPP

#include "Animal.hpp"
#include "Brain.hpp"

class Cat : public Animal
{
public:
    Cat(void);
    Cat(const Cat &rhs);
    ~Cat(void);
    Cat &operator=(const Cat &rhs);
    virtual void makeSound(void) const;
    Brain *getBrain(void);
    const Brain &getBrain(void) const;
private:
    Brain *brain;
};

#endif /* CAT_HPP */
