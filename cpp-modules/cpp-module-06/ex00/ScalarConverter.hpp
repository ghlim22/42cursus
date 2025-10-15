/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/13 18:33:32 by gylim             #+#    #+#             */
/*   Updated: 2024/02/14 16:44:02 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#include <string>
#ifndef SCALAR_CONVERTER_HPP
# define SCALAR_CONVERTER_HPP

class ScalarConverter
{
	public:
		// Destructor
		~ScalarConverter();	
        // Methods
        static void convert(const std::string &str);
    private:
		// Constructors
		ScalarConverter();
		ScalarConverter(const ScalarConverter &copy);
		// Operators
		ScalarConverter & operator=(const ScalarConverter &assign);	
};

#endif /* SCALAR_CONVERTER_HPP */