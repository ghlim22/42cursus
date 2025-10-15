/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/29 12:29:31 by gylim             #+#    #+#             */
/*   Updated: 2024/03/10 20:21:40 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <cstddef>
#include <list>
#include <vector>

class Node;

class PmergeMe
{
  public:
    typedef std::pair<int, int> pii_t;

    static void SortVector(std::vector<int> &input);
    static void SortList(std::list<int> &input);

  private:
    PmergeMe();
    ~PmergeMe();
    PmergeMe(const PmergeMe &other);
    PmergeMe &operator=(const PmergeMe &other);

    static void getOrder(std::vector<size_t> &seq, const size_t size);
    static void updateOrder(std::vector<size_t> &seq, const size_t pos);
    static void clearVector(std::vector<Node *> &seq);
    static void comparePairwise(std::vector<Node *> &seq,
                                std::vector<Node *> &chain);
    static void insert(std::vector<Node *> &seq, const size_t pairSize);
    static void insertBatch(std::vector<size_t> &order, size_t k,
                            std::vector<Node *> &seq, const size_t pairSize);
    static void sortVectorRecursive(std::vector<Node *> &seq,
                                    const size_t pairSize);

    static void sortListRecursive(std::list<Node> &seq, const size_t pairSize);
    static void comparePairsList(std::list<Node> &seq, std::list<Node> &main,
                                 std::list<Node> &losers);
    static void insertList(std::list<Node> &seq, const size_t pairSize);
    static void insertBatchList(std::list<size_t> &order, std::list<size_t>::iterator k,
                                std::list<Node> &seq, const size_t pairSize);
    static void getOrderList(std::list<size_t> &seq, const size_t size);
    static void updateOrderList(std::list<size_t> &seq, const size_t pos);
};
