/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Form.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/25 19:55:09 by gylim             #+#    #+#             */
/*   Updated: 2024/02/04 21:26:21 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Form.hpp"
#include "Bureaucrat.hpp"
#include <iostream>

/* Public member functions */

Form::Form(const std::string &name, int signGrade, int executeGrade)
    : mName(name)
    , mbSigned(false)
    , mSignGrade(signGrade)
    , mExcuteGrade(executeGrade)
{
    if (mSignGrade < HIGHEST_GRADE || mExcuteGrade < HIGHEST_GRADE) {
        throw Form::GradeTooHighException();
    }
    if (mSignGrade > LOWEST_GRADE || mExcuteGrade > LOWEST_GRADE) {
        throw Form::GradeTooLowException();
    }
}

Form::Form(const Form &src)
    : mName(src.mName)
    , mbSigned(src.mbSigned)
    , mSignGrade(src.mSignGrade)
    , mExcuteGrade(src.mExcuteGrade)
{
    if (mSignGrade < HIGHEST_GRADE || mExcuteGrade < HIGHEST_GRADE) {
        throw Form::GradeTooHighException();
    }
    if (mSignGrade > LOWEST_GRADE || mExcuteGrade > LOWEST_GRADE) {
        throw Form::GradeTooLowException();
    }
}

Form::~Form() {}

void Form::beSigned(const Bureaucrat &official)
{
    if (mbSigned) {
        std::cout << getName() << " has already been signed." << std::endl;
        return;
    }

    if (official.getGrade() > mSignGrade) {
        throw Form::GradeTooLowException();
    }

    mbSigned = true;
    std::cout << getName() << " is signed by " << official.getName() << "."
              << std::endl;
}

const std::string &Form::getName() const { return mName; }

int Form::getSignGrade() const { return mSignGrade; }

int Form::getExecuteGrade() const { return mExcuteGrade; }

bool Form::getSigned() const { return mbSigned; }

const char *Form::GradeTooHighException::what() const throw()
{
    return "Grade Too High!";
}

const char *Form::GradeTooLowException::what() const throw()
{
    return "Grade Too Low!";
}

/* Private member functions */
Form::Form()
    : mName("memo")
    , mbSigned(false)
    , mSignGrade(150)
    , mExcuteGrade(150)
{
    if (mSignGrade < HIGHEST_GRADE || mExcuteGrade < HIGHEST_GRADE) {
        throw Form::GradeTooHighException();
    }
    if (mSignGrade > LOWEST_GRADE || mExcuteGrade > LOWEST_GRADE) {
        throw Form::GradeTooLowException();
    }
}

Form &Form::operator=(const Form &rhs)
{
    if (this == &rhs) {
        return *this;
    }
    return *this;
}

std::ostream &operator<<(std::ostream &o, const Form &rhs)
{
    o << rhs.getName() << ", "
      << "signed: " << rhs.getSigned() << " sign grade: " << rhs.getSignGrade()
      << " execute grade: " << rhs.getExecuteGrade() << std::endl;

    return o;
}
