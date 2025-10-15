/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ShrubberyCreationForm.cpp                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/05 10:05:36 by gylim             #+#    #+#             */
/*   Updated: 2024/02/05 18:21:10 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ShrubberyCreationForm.hpp"
#include "AForm.hpp"
#include <fstream>

/* Public */

ShrubberyCreationForm::ShrubberyCreationForm(const std::string &target)
    : AForm("Shrubbery Creation", 145, 137)
    , mTarget(target)
{
}

ShrubberyCreationForm::ShrubberyCreationForm(const ShrubberyCreationForm &src)
    : AForm(src)
    , mTarget(src.mTarget)
{
}

ShrubberyCreationForm::~ShrubberyCreationForm() {}

/* Protected */

void ShrubberyCreationForm::action() const
{
    std::fstream fs((mTarget + "_shrubbery").c_str(),
                    std::ios_base::out | std::ios_base::trunc);

    if (!fs.is_open()) {
        return;
    }
    fs << "  /////@@@@@@)))" << std::endl
       << "/?/////?#@#$$$%$%" << std::endl
       << "$%$%//1@#$#$@@@@!!!" << std::endl
       << "  ##$%$##/@@#@@@" << std::endl
       << "        || " << std::endl
       << "      !//\\\\ " << std::endl;

    fs.close();
}

/* Private */

ShrubberyCreationForm::ShrubberyCreationForm()
    : AForm("Shrubbery Creation", 145, 137)
    , mTarget("none")
{
}

ShrubberyCreationForm &
ShrubberyCreationForm::operator=(const ShrubberyCreationForm &rhs)
{
    if (this == &rhs) {
        return *this;
    }

    return *this;
}
