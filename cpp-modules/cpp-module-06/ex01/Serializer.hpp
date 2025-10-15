/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Serializer.hpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/14 18:19:19 by gylim             #+#    #+#             */
/*   Updated: 2024/02/14 18:32:51 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef SERIALIZER_HPP
#define SERIALIZER_HPP

#include <stdint.h>

struct Data;

class Serializer
{
  public:
    // Destructor
    ~Serializer();
	static uintptr_t serialize(Data *ptr);
	static Data *deserialize(uintptr_t raw);

  private:
    // Constructors
    Serializer();
    Serializer(const Serializer &copy);
    // Operators
    Serializer &operator=(const Serializer &assign);
};

#endif /* DATA_HPP */
