/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/18 20:25:53 by gylim             #+#    #+#             */
/*   Updated: 2023/11/19 16:24:48 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "Animal.hpp"
#include "Cat.hpp"
#include "Dog.hpp"
#include "WrongAnimal.hpp"
#include "WrongCat.hpp"

int main(void)
{
    Animal const *meta = new Animal();
    Animal const *i = new Cat();
    Animal const *j = new Dog();
    
    std::cout << i->getType() << std::endl;
    std::cout << j->getType() << std::endl;
    std::cout << meta->getType() << std::endl;

    i->makeSound();
    j->makeSound();
    meta->makeSound();

    WrongAnimal const *c = new WrongCat();

    std::cout << c->getType() << std::endl;
    c->makeSound();

    WrongCat d;
    std::cout << d.getType() << std::endl;
    d.makeSound();


    delete meta;
    delete i;
    delete j;
    delete c;

    return (0);
}
