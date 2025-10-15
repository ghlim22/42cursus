/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   AForm.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/04 21:49:08 by gylim             #+#    #+#             */
/*   Updated: 2024/02/05 10:40:33 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#include <exception>
#ifndef AFORM_HPP
#define FORM_HPP

#include <string>

class Bureaucrat;

class AForm
{
  public:
    AForm(const std::string &name, int signGrade, int executeGrade);
    AForm(const AForm &src);
    virtual ~AForm();
    void beSigned(const Bureaucrat &official);
    void execute(const Bureaucrat &executor) const;
    int getExecuteGrade() const;
    const std::string &getName() const;
    bool getSigned() const;
    int getSignGrade() const;
    class GradeTooHighException : public std::exception
    {
      public:
        const char *what() const throw();
    };
    class GradeTooLowException : public std::exception
    {
      public:
        const char *what() const throw();
    };
    class UnsignedFormException : public std::exception
    {
      public:
        const char *what() const throw();
    };

  protected:
    virtual void action() const = 0;

  private:
    AForm();
    AForm &operator=(const AForm &rhs);

  private:
    const std::string mName;
    bool mbSigned;
    const int mSignGrade;
    const int mExcuteGrade;
};

std::ostream &operator<<(std::ostream &o, const AForm &rhs);

#endif /* FORM_HPP */
