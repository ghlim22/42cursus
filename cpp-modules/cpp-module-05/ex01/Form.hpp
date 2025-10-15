/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Form.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/25 19:34:44 by gylim             #+#    #+#             */
/*   Updated: 2024/02/04 20:43:55 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef FORM_HPP
#define FORM_HPP

#include <string>

class Bureaucrat;

class Form
{
  public:
    Form(const std::string &name, int signGrade, int executeGrade);
    Form(const Form &src);
    ~Form();
    void beSigned(const Bureaucrat &official);
    const std::string &getName() const;
    int getSignGrade() const;
    int getExecuteGrade() const;
    bool getSigned() const;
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
    Form();
    Form &operator=(const Form &rhs);

  private:
    const std::string mName;
    bool mbSigned;
    const int mSignGrade;
    const int mExcuteGrade;
};

std::ostream &operator<<(std::ostream &o, const Form &rhs);

#endif /* FORM_HPP */
