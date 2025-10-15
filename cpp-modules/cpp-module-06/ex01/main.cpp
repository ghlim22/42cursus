/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/14 18:27:16 by gylim             #+#    #+#             */
/*   Updated: 2024/02/14 18:37:02 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Data.hpp"
#include "Serializer.hpp"
#include <cassert>
#include <iostream>

int main(void)
{
    Data someData = {14};
    uintptr_t raw = Serializer::serialize(&someData);
    Data *ptrToSomeData = Serializer::deserialize(raw);
    assert(&someData == ptrToSomeData);
    std::cout << "success!" << std::endl;
    return 0;
}