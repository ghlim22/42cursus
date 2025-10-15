/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/20 18:16:28 by gylim             #+#    #+#             */
/*   Updated: 2024/02/04 21:35:07 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Bureaucrat.hpp"
#include "Form.hpp"
#include <iostream>

int main(void)
{
    /* Initializer test */
    try {
    Form f1("test1", 0, 1);
    std::cout << f1 << std::endl;
    } catch (const Form::GradeTooHighException &e) {
        std::cout << "Exception: " << e.what() << std::endl;
    } catch (const Form::GradeTooLowException &e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }

    try {
    Form f2("test2", 151, 1);
    std::cout << f2 << std::endl;
    } catch (const Form::GradeTooHighException &e) {
        std::cout << "Exception: " << e.what() << std::endl; 
    } catch (const Form::GradeTooLowException &e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }

    try {
    Form f3("test", 42, 0);
    std::cout << f3 << std::endl;
    } catch (const Form::GradeTooHighException &e) {
        std::cout << "Exception: " << e.what() << std::endl; 
    } catch (const Form::GradeTooLowException &e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }

    try {
    Form f4("test", 42, 151);
    std::cout << f4 << std::endl;
    } catch (const Form::GradeTooHighException &e) {
        std::cout << "Exception: " << e.what() << std::endl; 
    } catch (const Form::GradeTooLowException &e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }

    try {
    Form f5("test", 42, 17);
    std::cout << f5 << std::endl;
    } catch (const Form::GradeTooHighException &e) {
        std::cout << "Exception: " << e.what() << std::endl; 
    } catch (const Form::GradeTooLowException &e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }

    /* Sign form test */
    Bureaucrat b1("James", 41);
    Form f6("doc1", 42, 17);
    b1.signForm(f6);
    std::cout << f6 << std::endl;
    
    Bureaucrat b2("Kim", 94);
    Form f7("doc1", 42, 17);
    b2.signForm(f7);
    std::cout << f7 << std::endl;

    return 0;
}
