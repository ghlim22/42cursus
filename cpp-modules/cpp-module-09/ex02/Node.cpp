/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Node.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/09 09:45:17 by gylim             #+#    #+#             */
/*   Updated: 2024/03/10 15:39:09 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Node.hpp"
#include "PmergeMe.hpp"
#include <cstddef>

// Public

Node::Node()
    : mData(0)
    , mNext(NULL)
{
}

Node::Node(const int data, Node *next)
    : mData(data)
    , mNext(next)
{
}

Node::Node(const Node &other)
    : mData(other.mData)
    , mNext(other.mNext)
{
}

Node::~Node()
{
    // if (mNext != NULL) {
    //     delete mNext;
    // }
}

Node &Node::operator=(const Node &other)
{
    if (this == &other) {
        return *this;
    }

    mData = other.mData;
    mNext = other.mNext;

    return *this;
}

bool Node::operator<(const Node &other) const { return mData < other.mData; }

void Node::Connect(Node &other)
{
    Node *cur = this;
    while (cur->mNext != NULL) {
        cur = cur->mNext;
    }
    cur->mNext = &other;
}

Node *Node::Disconnect(const size_t pairSize)
{
    if (mData == -1) {
        return mNext;
    }

    Node *prev;
    Node *cur = this;
    for (size_t i = 0; i < pairSize / 2 && cur != NULL; ++i) {
        prev = cur;
        cur = cur->mNext;
    }
    prev->mNext = NULL;
    return cur;
}

int Node::GetData() const { return mData; }

bool Node::ComparePointers(const Node *lhs, const Node *rhs)
{
    return *lhs < *rhs;
}

// Private
