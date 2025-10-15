/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/27 14:09:38 by gylim             #+#    #+#             */
/*   Updated: 2024/02/27 17:31:31im            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"
#include <cstdlib>
#include <iostream>

int main(int argc, char *argv[])
{
    if (argc != 2) {
        std::cout << "Usage: ./BTC <input file>" << std::endl;
        return EXIT_SUCCESS;
    }

    BitcoinExchange::Execute(argv[1]);

    return EXIT_SUCCESS;
}
