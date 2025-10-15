/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/02 16:15:02 by gylim             #+#    #+#             */
/*   Updated: 2023/11/02 20:40:30 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "Harl.hpp"

#define FALLTHROUGH __attribute__((fallthrough));

int main(int argc, char *argv[])
{
	const std::string levels[4] = {
		"DEBUG",
		"INFO",
		"WARNING",
		"ERROR"};
	std::string param;
	Harl harl;
	int level_number = -1;

	if (argc != 2)
	{
		std::cout << "harlFilter: usage: ./harlFilter <level>"
				  << std::endl;
		return (0);
	}
	param = argv[1];
	for (int i = 0; i < 4; ++i)
	{
		if (param.compare(levels[i]) == 0)
		{
			level_number = i;
			break;
		}
	}
	switch (level_number)
	{
	case (0):
		harl.complain(levels[0]);
		FALLTHROUGH
	case (1):
		harl.complain(levels[1]);
		// FALLTHROUGH
	case (2):
		harl.complain(levels[2]);
		// FALLTHROUGH
	case (3):
		harl.complain(levels[3]);
		break;
	default:
		std::cout << "[ Probably complaning about insignificant problems ]"
				  << std::endl;
		break;
	}

	return (0);
}
