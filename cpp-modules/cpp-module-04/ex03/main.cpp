/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/19 16:08:24 by gylim             #+#    #+#             */
/*   Updated: 2023/12/20 15:31:12 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>

#include "Character.hpp"
#include "Cure.hpp"
#include "ICharacter.hpp"
#include "Ice.hpp"
#include "MateriaSource.hpp"

int main(void)
{
    IMateriaSource *src = new MateriaSource();
    Ice *test0 = new Ice();
    Cure *test1 = new Cure();
    src->learnMateria(test0);
    src->learnMateria(test1);
    delete test0;
    delete test1;

    ICharacter *me = new Character("me");

    AMateria *tmp;
    tmp = src->createMateria("ice");
    me->equip(tmp);
    delete tmp;

    tmp = src->createMateria("cure");
    me->equip(tmp);
    delete tmp;

    ICharacter *bob = new Character("bob");

    me->use(0, *bob);
    me->use(1, *bob);

    // Deep copy test
    Character jason("jason");
    Character eric("eric");

    std::cout << std::endl;
    {
        Character joe("joe");
        Ice ice0;
        Cure cure0;
        Ice ice1;
        Cure cure1;

        joe.equip(&ice0);
        joe.equip(&cure0);
        joe.equip(&ice1);
        joe.equip(&cure1);

        for (int i = 0; i < 4; ++i)
        {
            joe.use(i, jason);
        }

        jason = joe;
    }
    std::cout << std::endl;

    std::cout << "jason -> joe" << std::endl;
    for (int i = 0; i < 4; ++i)
    {
        jason.use(i, eric);
    }

    delete bob;
    delete me;
    delete src;

    return 0;
}
