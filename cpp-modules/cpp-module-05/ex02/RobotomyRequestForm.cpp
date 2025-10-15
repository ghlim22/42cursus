/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RobotomyRequestForm.cpp                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/05 13:28:13 by gylim             #+#    #+#             */
/*   Updated: 2024/02/05 18:23:40 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <unistd.h>
#include "RobotomyRequestForm.hpp"
#include "AForm.hpp"

/* Public */

RobotomyRequestForm::RobotomyRequestForm(const std::string target)
    : AForm("Robotomy Request", 72, 45)
    , mTarget(target)
{
}

RobotomyRequestForm::RobotomyRequestForm(const RobotomyRequestForm &src)
    : AForm(src)
    , mTarget(src.mTarget)
{
}

RobotomyRequestForm::~RobotomyRequestForm() {}

/* Protected */

void RobotomyRequestForm::action() const
{
    std::srand(std::time(NULL));

    for (int i = 0; i < 5; ++i) {
        std::cout << "grrr...r.r.r.r" << std::endl;
        sleep(1);
    }
    if (std::rand() % 2 == 1) {
        std::cout << mTarget << " has been robotomized successfully."
                  << std::endl;
    } else {
        std::cout << "Robotomy failed." << std::endl;
    }
}

/* Private */

RobotomyRequestForm::RobotomyRequestForm()
    : AForm("Robotomy Request", 72, 45)
    , mTarget("none")
{
}

RobotomyRequestForm &RobotomyRequestForm::operator=(const RobotomyRequestForm &rhs)
{
    if (this == &rhs) {
        return *this;
    }
    return *this;
}
