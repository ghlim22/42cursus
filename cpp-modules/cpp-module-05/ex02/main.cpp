/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/20 18:16:28 by gylim             #+#    #+#             */
/*   Updated: 2024/02/05 18:15:13 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "AForm.hpp"
#include "Bureaucrat.hpp"
#include "PresidentialPardonForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include <iostream>

int main(void)
{
    /* ShrubberyCreationForm test */
    {
        Bureaucrat james("james", 146);
        ShrubberyCreationForm scf("home");
        james.signForm(scf);
        james.executeForm(scf);
    }
    {
        Bureaucrat james("james", 143);
        ShrubberyCreationForm scf("home");
        james.signForm(scf);
        james.executeForm(scf);
    }
    {
        Bureaucrat james("james", 112);
        ShrubberyCreationForm scf("home");
        james.signForm(scf);
        james.executeForm(scf);
    }

    /* RobotomyRequestForm test */
    {
        Bureaucrat james("james", 73);
        RobotomyRequestForm rrf("intra");
        james.signForm(rrf);
        james.executeForm(rrf);
    }
    {
        Bureaucrat james("james", 72);
        RobotomyRequestForm rrf("intra");
        james.signForm(rrf);
        james.executeForm(rrf);
    }
    {
        Bureaucrat james("james", 45);
        RobotomyRequestForm rrf("intra");
        james.signForm(rrf);
        james.executeForm(rrf);
    }

    /* PresidentialPardonForm test */
    {
        Bureaucrat james("james", 26);
        PresidentialPardonForm ppf("42");
        james.signForm(ppf);
        james.executeForm(ppf);
    }
    {
        Bureaucrat james("james", 25);
        PresidentialPardonForm ppf("42");
        james.signForm(ppf);
        james.executeForm(ppf);
    }
    {
        Bureaucrat james("james", 5);
        PresidentialPardonForm ppf("42");
        james.signForm(ppf);
        james.executeForm(ppf);
    }

    return 0;
}
