/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PresidentialPardonForm.cpp                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/05 13:59:10 by gylim             #+#    #+#             */
/*   Updated: 2024/02/05 18:23:40 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PresidentialPardonForm.hpp"
#include "AForm.hpp"
#include <iostream>

/* Public */
PresidentialPardonForm::PresidentialPardonForm(const std::string target)
    : AForm("Presidential Pardon", 25, 5)
    , mTarget(target)
{
}

PresidentialPardonForm::PresidentialPardonForm(
    const PresidentialPardonForm &src)
    : AForm(src)
    , mTarget(src.mTarget)
{
}

PresidentialPardonForm::~PresidentialPardonForm() {}

/* Protected */

void PresidentialPardonForm::action() const
{
    std::cout << mTarget << " has been pardoned by Zaphod Beeblebrox."
              << std::endl;
}

/* Private */

PresidentialPardonForm::PresidentialPardonForm()
    : AForm("Presidential Pardon", 25, 5)
{
}

PresidentialPardonForm &
PresidentialPardonForm::operator=(const PresidentialPardonForm &rhs)
{
    if (this == &rhs) {
        return *this;
    }
    return *this;
}
