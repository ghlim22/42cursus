/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/20 18:16:28 by gylim             #+#    #+#             */
/*   Updated: 2024/02/05 21:49:14 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "AForm.hpp"
#include "Bureaucrat.hpp"
#include "Intern.hpp"

int main(void)
{
    {
        Intern intern01;
        AForm *form = intern01.makeForm("robotomy request", "intra");
        if (form != NULL) {
            Bureaucrat b1("James", 45);
            b1.signForm(*form);
            b1.executeForm(*form);
            delete form;
        }
    }
    {
        Intern intern01;
        AForm *form = intern01.makeForm("presidential pardon", "intra");
        if (form != NULL) {
            Bureaucrat b1("James", 5);
            b1.signForm(*form);
            b1.executeForm(*form);
            delete form;
        }
    }
    {
        Intern intern01;
        AForm *form = intern01.makeForm("shrubbery creation", "intra");
        if (form != NULL) {
            Bureaucrat b1("James", 137);
            b1.signForm(*form);
            b1.executeForm(*form);
            delete form;
        }
    }
    {
        Intern intern01;
        AForm *form = intern01.makeForm("random form", "intra");
        if (form != NULL) {
            Bureaucrat b1("James", 137);
            b1.signForm(*form);
            b1.executeForm(*form);
            delete form;
        }
    }

    return 0;
}
