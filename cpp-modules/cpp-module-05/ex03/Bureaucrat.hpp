/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Bureaucrat.hpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/20 18:17:33 by gylim             #+#    #+#             */
/*   Updated: 2024/02/05 17:56:47 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef BUREAUCRAT_HPP
#define BUREAUCRAT_HPP

#include <exception>
#include <ostream>
#include <string>

#define LOWEST_GRADE (150)
#define HIGHEST_GRADE (1)

class AForm;

class Bureaucrat
{
  public:
    Bureaucrat(const std::string &name, int grade);
    Bureaucrat(const Bureaucrat &src);
    ~Bureaucrat();
    void decrementGrade();
    void incrementGrade();
    void executeForm(const AForm &form) const;
    int getGrade() const;
    const std::string &getName() const;
    void signForm(AForm &form) const;
    class GradeTooHighException : public std::exception
    {
      public:
        virtual const char *what() const throw();
    };
    class GradeTooLowException : public std::exception
    {
      public:
        virtual const char *what() const throw();
    };

  private:
    Bureaucrat();
    Bureaucrat &operator=(const Bureaucrat &rhs);

  private:
    const std::string mName;
    int mGrade; /* Ranges from 1 (the highest) to 150 (the lowest) */
};

std::ostream &operator<<(std::ostream &o, const Bureaucrat &rhs);

#endif /* BUREAUCRAT_HPP */
