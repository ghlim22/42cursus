/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   AForm.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/04 21:50:52 by gylim             #+#    #+#             */
/*   Updated: 2024/02/05 10:42:09 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "AForm.hpp"
#include "Bureaucrat.hpp"
#include <iostream>

/* Public member functions */

AForm::AForm(const std::string &name, int signGrade, int executeGrade)
    : mName(name)
    , mbSigned(false)
    , mSignGrade(signGrade)
    , mExcuteGrade(executeGrade)
{
    if (mSignGrade < HIGHEST_GRADE || mExcuteGrade < HIGHEST_GRADE) {
        throw AForm::GradeTooHighException();
    }
    if (mSignGrade > LOWEST_GRADE || mExcuteGrade > LOWEST_GRADE) {
        throw AForm::GradeTooLowException();
    }
}

AForm::AForm(const AForm &src)
    : mName(src.mName)
    , mbSigned(src.mbSigned)
    , mSignGrade(src.mSignGrade)
    , mExcuteGrade(src.mExcuteGrade)
{
    if (mSignGrade < HIGHEST_GRADE || mExcuteGrade < HIGHEST_GRADE) {
        throw AForm::GradeTooHighException();
    }
    if (mSignGrade > LOWEST_GRADE || mExcuteGrade > LOWEST_GRADE) {
        throw AForm::GradeTooLowException();
    }
}

AForm::~AForm() {}

void AForm::beSigned(const Bureaucrat &official)
{
    if (mbSigned) {
        std::cout << getName() << " has already been signed." << std::endl;
        return;
    }

    if (official.getGrade() > mSignGrade) {
        throw AForm::GradeTooLowException();
    }

    mbSigned = true;
    std::cout << getName() << " is signed by " << official.getName() << "."
              << std::endl;
}


void AForm::execute(const Bureaucrat &executor) const
{
    if (!mbSigned) {
        throw AForm::UnsignedFormException();
    }
    if (getExecuteGrade() < executor.getGrade()) {
        throw AForm::GradeTooLowException();
    }
    action();
}

int AForm::getExecuteGrade() const { return mExcuteGrade; }
const std::string &AForm::getName() const { return mName; }
bool AForm::getSigned() const { return mbSigned; }
int AForm::getSignGrade() const { return mSignGrade; }

const char *AForm::GradeTooHighException::what() const throw()
{
    return "Grade Too High!";
}

const char *AForm::GradeTooLowException::what() const throw()
{
    return "Grade Too Low!";
}

const char *AForm::UnsignedFormException::what() const throw()
{
    return "Unsigned Form!";
}

/* Private member functions */
AForm::AForm()
    : mName("memo")
    , mbSigned(false)
    , mSignGrade(150)
    , mExcuteGrade(150)
{
    if (mSignGrade < HIGHEST_GRADE || mExcuteGrade < HIGHEST_GRADE) {
        throw AForm::GradeTooHighException();
    }
    if (mSignGrade > LOWEST_GRADE || mExcuteGrade > LOWEST_GRADE) {
        throw AForm::GradeTooLowException();
    }
}

AForm &AForm::operator=(const AForm &rhs)
{
    if (this == &rhs) {
        return *this;
    }
    return *this;
}

std::ostream &operator<<(std::ostream &o, const AForm &rhs)
{
    o << rhs.getName() << ", "
      << "signed: " << rhs.getSigned() << " sign grade: " << rhs.getSignGrade()
      << " execute grade: " << rhs.getExecuteGrade() << std::endl;

    return o;
}
