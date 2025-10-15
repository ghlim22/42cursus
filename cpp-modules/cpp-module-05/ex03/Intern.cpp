/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Intern.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/05 21:44:31 by gylim             #+#    #+#             */
/*   Updated: 2024/02/05 21:50:21 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Intern.hpp"
#include "AForm.hpp"
#include "PresidentialPardonForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include <iostream>

AForm *newPresidentialPardon(const std::string &target)
{
    return (new PresidentialPardonForm(target));
}

AForm *newRobotomyRequest(const std::string &target)
{
    return (new RobotomyRequestForm(target));
}

AForm *newShrubberyCreation(const std::string &target)
{
    return (new ShrubberyCreationForm(target));
}

/* Public */

Intern::Intern() {}

Intern::Intern(const Intern &src) { (void)src; }

Intern::~Intern() {}

Intern &Intern::operator=(const Intern &rhs)
{
    if (this == &rhs) {
        return *this;
    }
    return *this;
}

AForm *Intern::makeForm(const std::string &name,
                        const std::string &target) const
{
    const std::string FORM_NAMES[3] = {
        "presidential pardon", "robotomy request", "shrubbery creation"};
    AForm *(*const FORM_FUNC[3])(const std::string &) = {
        &newPresidentialPardon, &newRobotomyRequest, &newShrubberyCreation};

    for (int i = 0; i < 3; ++i) {
        if (name == FORM_NAMES[i]) {
            std::cout << "Intern creates " << FORM_NAMES[i] << std::endl;
            return (FORM_FUNC[i](target));
        }
    }
    std::cout << "There's no form name matched" << std::endl;
    return (NULL);
}
