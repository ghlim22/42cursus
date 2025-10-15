/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Bureaucrat.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/22 20:56:33 by gylim             #+#    #+#             */
/*   Updated: 2024/01/25 20:00:37 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Bureaucrat.hpp"

/* Public member functions */

Bureaucrat::Bureaucrat(const std::string &name, int grade)
    : mName(name)
    , mGrade(grade)
{
    if (mGrade < HIGHEST_GRADE) {
        throw Bureaucrat::GradeTooHighException();
    } else if (mGrade > LOWEST_GRADE) {
        throw Bureaucrat::GradeTooLowException();
    }
}

Bureaucrat::Bureaucrat(const Bureaucrat &src)
    : mName(src.mName)
    , mGrade(src.mGrade)
{
    if (mGrade < HIGHEST_GRADE) {
        throw Bureaucrat::GradeTooHighException();
    } else if (mGrade > LOWEST_GRADE) {
        throw Bureaucrat::GradeTooLowException();
    }
}

Bureaucrat::~Bureaucrat() {}

void Bureaucrat::decrementGrade()
{
    if (mGrade + 1 > LOWEST_GRADE) {
        throw Bureaucrat::GradeTooLowException();
    }
    ++mGrade;
}

void Bureaucrat::incrementGrade()
{
    if (mGrade - 1 < HIGHEST_GRADE) {
        throw Bureaucrat::GradeTooHighException();
    }
    --mGrade;
}

int Bureaucrat::getGrade() const { return mGrade; }

const std::string &Bureaucrat::getName() const { return mName; }

const char *Bureaucrat::GradeTooHighException::what() const throw()
{
    return "Grade Too High!";
}

const char *Bureaucrat::GradeTooLowException::what() const throw()
{
    return "Grade Too Low!";
}

/* Private member functions */

Bureaucrat::Bureaucrat()
    : mName("Jane Doe")
    , mGrade(42)
{
}

Bureaucrat &Bureaucrat::operator=(const Bureaucrat &rhs)
{
    if (this == &rhs) {
        return *this;
    }

    mGrade = rhs.mGrade;
    // how to handle a constant name?
    return *this;
}

/* Non-member functions */

std::ostream &operator<<(std::ostream &o, const Bureaucrat &rhs)
{
    o << rhs.getName() << ", "
      << "bureaucrat grade " << rhs.getGrade();
    return o;
}
