/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/18 20:25:53 by gylim             #+#    #+#             */
/*   Updated: 2023/11/19 16:25:47 by gylim            ###   ########.fr       */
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
    Animal *animals[100];

    for (int i = 0; i < 50; ++i)
        animals[i] = new Cat();
    for (int i = 0; i < 50; ++i)
        animals[i + 50] = new Dog();

    Cat a;
    {
    Cat b;
    
    a.getBrain()->set_ideas("I'm A", 5);
    b.getBrain()->set_ideas("I'm B", 5);
    a.getBrain()->print_ideas();
    b.getBrain()->print_ideas();
    a = b;
    }
    a.getBrain()->print_ideas();

    for (int i = 0; i < 100; ++i)
        delete animals[i];

    //Animal c;

    return (0);
}
