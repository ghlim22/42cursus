/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/20 18:16:28 by gylim             #+#    #+#             */
/*   Updated: 2024/02/04 21:05:47 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Bureaucrat.hpp"
#include <iostream>

int main(void)
{
    /* Initializer test */
    try {
        Bureaucrat jamie("Jamie", 151);
        std::cout << jamie << std::endl;
    } catch (const Bureaucrat::GradeTooHighException &e) {
        std::cout << "Exception: " << e.what() << std::endl;

    } catch (const Bureaucrat::GradeTooLowException &e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }

    try {
        Bureaucrat jamie("Jamie", 0);
        std::cout << jamie << std::endl;
    } catch (const Bureaucrat::GradeTooHighException &e) {
        std::cout << "Exception: " << e.what() << std::endl;

    } catch (const Bureaucrat::GradeTooLowException &e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }

    try {
        Bureaucrat jamie("Jamie", 42);
        std::cout << jamie << std::endl;
    } catch (const Bureaucrat::GradeTooHighException &e) {
        std::cout << "Exception: " << e.what() << std::endl;

    } catch (const Bureaucrat::GradeTooLowException &e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }

    /* Increment test */
    try {
        Bureaucrat jamie("Jamie", 1);
        jamie.incrementGrade();
        std::cout << jamie << std::endl;
    } catch (const Bureaucrat::GradeTooHighException &e) {
        std::cout << "Exception: " << e.what() << std::endl;
    } catch (const Bureaucrat::GradeTooLowException &e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }
    
    try {
        Bureaucrat jamie("Jamie", 42);
        jamie.incrementGrade();
        std::cout << jamie << std::endl;
    } catch (const Bureaucrat::GradeTooHighException &e) {
        std::cout << "Exception: " << e.what() << std::endl;

    } catch (const Bureaucrat::GradeTooLowException &e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }

	/* Decrement test */
    try {
        Bureaucrat jamie("Jamie", 150);
        jamie.decrementGrade();
        std::cout << jamie << std::endl;
    } catch (const Bureaucrat::GradeTooHighException &e) {
        std::cout << "Exception: " << e.what() << std::endl;

    } catch (const Bureaucrat::GradeTooLowException &e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }

    try {
        Bureaucrat jamie("Jamie", 149);
        jamie.decrementGrade();
        std::cout << jamie << std::endl;
    } catch (const Bureaucrat::GradeTooHighException &e) {
        std::cout << "Exception: " << e.what() << std::endl;

    } catch (const Bureaucrat::GradeTooLowException &e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }

    return 0;
}
