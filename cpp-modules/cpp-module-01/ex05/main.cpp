/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/02 16:15:02 by gylim             #+#    #+#             */
/*   Updated: 2023/11/02 18:41:45 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "Harl.hpp"

const std::string levels[4] = {
    "DEBUG",
    "INFO",
    "WARNING",
    "ERROR"};

int main(void)
{
    Harl harl;

    for (int i = 0; i < 4; ++i)
        harl.complain(levels[i]);
    std::cout << "[HAPPY]"
              << std::endl;
    harl.complain("HAPPY");

    return 0;
}