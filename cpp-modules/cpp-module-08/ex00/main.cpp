/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/24 20:42:40 by gylim             #+#    #+#             */
/*   Updated: 2024/02/26 10:46:26 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <vector>
#include "easyfind.hpp"

int main(void)
{
	std::vector<int> v;

	for (int i = 0; i < 10; ++i) {
		v.push_back(i);
	}

	std::vector<int>::iterator it = easyfind(v, 7);
	if (it != v.end()) {
		std::cout << "find: success" << std::endl;
	} else {
		std::cout << "find: failed" << std::endl;
	}
	
	std::vector<int>::iterator it2 = easyfind(v, 17);
	if (it2 != v.end()) {
		std::cout << "find: success" << std::endl;
	} else {
		std::cout << "find: failed" << std::endl;
	}
	
	return 0;
}
