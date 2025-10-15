/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Array.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/17 21:22:23 by gylim             #+#    #+#             */
/*   Updated: 2024/02/19 15:24:28 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef ARRAY_HPP
#define ARRAY_HPP
#include <cstddef>
#include <cstring>
#include <exception>

template <typename T>
class Array
{
  public:
    Array<T>()
        : mData(NULL)
        , mSize(0){};
    Array<T>(unsigned int n)
        : mData(new T[n])
        , mSize(n){};
    Array<T>(const Array<T> &other)
        : mSize(other.mSize)
    {
        if (mSize == 0 || other.mData == NULL) {
            mData = NULL;
            return;
        }
        mData = new T[mSize];
        std::memcpy(mData, other.mData, sizeof(T) * mSize);
    };
    Array<T> &operator=(const Array<T> &rhs)
    {
        if (this == &rhs) {
            return *this;
        }
        if (mSize > 0 && mData != NULL) {
            delete[] mData;
            mData = NULL;
            mSize = 0;
        }
        if (rhs.mSize > 0 && rhs.mData != NULL) {
            mSize = rhs.mSize;
            mData = new T[mSize];
            std::memcpy(mData, rhs.mData, sizeof(T) * mSize);
        }
    }
    const T &operator[](std::size_t index) const
    {
        if (index >= mSize) {
            throw std::exception();
        }
        return mData[index];
    }
    T &operator[](size_t index)
    {
        if (index >= mSize) {
            throw std::exception();
        }
        return mData[index];
    }
    std::size_t size() const { return mSize; }

  private:
    T *mData;
    std::size_t mSize;
};

#endif /* ARRAY_HPP */
