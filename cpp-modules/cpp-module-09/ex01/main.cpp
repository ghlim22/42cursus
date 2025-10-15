/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/26 15:43:16 by gylim             #+#    #+#             */
/*   Updated: 2024/02/27 13:02:27 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"
#include <cstdlib>
#include <iostream>

int main(int argc, char *argv[])
{
    if (argc != 2) {
        std::cout << "Error" << std::endl;
        return EXIT_SUCCESS;
    }
    long res = 0;
    if (RPN::TryCalculate(&res, argv[1])) {
        std::cout << res << std::endl;
    } else {
        std::cout << "Error" << std::endl;
    }
    return EXIT_SUCCESS;
}
