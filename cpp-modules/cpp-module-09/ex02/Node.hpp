/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Node.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/09 09:37:50 by gylim             #+#    #+#             */
/*   Updated: 2024/03/10 15:39:11 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <cstddef>
class Node
{
  public:
    Node();
    Node(const int data, Node *next);
    Node(const Node &other);

    ~Node();

    Node &operator=(const Node &other);
    bool operator<(const Node &other) const;

    void Connect(Node &other);
    Node *Disconnect(const size_t pairSize);
    int GetData() const;
    static bool ComparePointers(const Node *lhs, const Node *rhs);

  private:
    int mData;
    Node *mNext;
};