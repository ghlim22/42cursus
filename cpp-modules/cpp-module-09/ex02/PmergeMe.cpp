/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/29 12:32:57 by gylim             #+#    #+#             */
/*   Updated: 2024/03/10 21:53:04 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"
#include "Node.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>

// Public

// Private

PmergeMe::PmergeMe() {}
PmergeMe::~PmergeMe() {}
PmergeMe::PmergeMe(const PmergeMe &other) { (void)other; }
PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
    if (this == &other) {
        return *this;
    }
    (void)other;
    return *this;
}

void PmergeMe::getOrder(std::vector<size_t> &seq, const size_t size)
{
    size_t prev2 = 1;
    size_t prev = 1;
    size_t cur = 1;
    do {
        seq.push_back(cur - 1);
        prev2 = prev;
        prev = cur;
        cur = prev2 * 2 + prev;
    } while (cur < size);
    seq.push_back(size - 1);
}

void PmergeMe::updateOrder(std::vector<size_t> &seq, const size_t pos)
{
    for (size_t i = 0; i < seq.size(); ++i) {
        if (pos <= seq[i]) {
            ++seq[i];
        }
    }
}

void PmergeMe::clearVector(std::vector<Node *> &seq)
{
    for (size_t i = 0; i < seq.size(); ++i) {
        if (seq[i] != NULL) {
            delete seq[i];
        }
    }
}

void PmergeMe::comparePairwise(std::vector<Node *> &seq,
                               std::vector<Node *> &chain)
{
    for (size_t i = 0; i < seq.size() - 1; i += 2) {
        Node *winner;
        Node *loser;
        if (seq[i]->GetData() < seq[i + 1]->GetData()) {
            winner = new Node(*seq[i + 1]);
            loser = new Node(*seq[i]);
        } else {
            winner = new Node(*seq[i]);
            loser = new Node(*seq[i + 1]);
        }
        winner->Connect(*loser);
        chain.push_back(winner);
    }
}

void PmergeMe::insert(std::vector<Node *> &seq, const size_t pairSize)
{
    std::vector<size_t> order;
    getOrder(order, seq.size());

    size_t cnt = seq.size();
    for (size_t i = 0; i < order.size(); ++i) {
        assert(order[i] < seq.size());
        insertBatch(order, i, seq, pairSize);
    }
    assert(seq.size() == cnt * 2);
}

void PmergeMe::insertBatch(std::vector<size_t> &order, size_t k,
                           std::vector<Node *> &seq, const size_t pairSize)
{
    if (k == 0) {
        seq.insert(seq.begin(), seq[0]->Disconnect(pairSize));
        updateOrder(order, 0);
        return;
    }
    for (size_t i = order[k]; i > order[k - 1]; --i) {
        Node *elem = seq[i]->Disconnect(pairSize);
        if (elem == NULL) {
            continue;
        }
        std::vector<Node *>::iterator pos = std::lower_bound(
            seq.begin(), seq.begin() + i, elem, Node::ComparePointers);
        const size_t insertedIdx = std::distance(seq.begin(), pos);
        seq.insert(pos, elem);
        updateOrder(order, insertedIdx);
        if (insertedIdx <= i) {
            ++i;
        }
    }
}

void PmergeMe::sortVectorRecursive(std::vector<Node *> &seq,
                                   const size_t pairSize)
{
    if (seq.size() <= 1) {
        return;
    }
    if (seq.size() == 2) {
        if (*seq[1] < *seq[0]) {
            std::swap(seq[0], seq[1]);
        }
        return;
    }

    std::vector<Node *> chain;
    comparePairwise(seq, chain);

    sortVectorRecursive(chain, pairSize * 2);

    if (seq.size() % 2 != 0) {
        chain.push_back(new Node(-1, new Node(*seq.back())));
    }
    insert(chain, pairSize);
    if (seq.size() % 2 != 0) {
        delete chain.back();
        chain.pop_back();
    }
    clearVector(seq);
    seq = chain;
}

void PmergeMe::SortVector(std::vector<int> &input)
{
    std::vector<Node *> seq;

    for (size_t i = 0; i < input.size(); ++i) {
        seq.push_back(new Node(input[i], NULL));
    }

    sortVectorRecursive(seq, 2);

    for (size_t i = 0; i < seq.size(); ++i) {
        input[i] = seq[i]->GetData();
    }

    clearVector(seq);
}

// List

void PmergeMe::SortList(std::list<int> &input)
{
    std::list<Node> seq;

    for (std::list<int>::iterator i = input.begin(); i != input.end(); ++i) {
        seq.push_back(Node(*i, NULL));
    }

    sortListRecursive(seq, 2);

    input.clear();
    for (std::list<Node>::iterator i = seq.begin(); i != seq.end(); ++i) {
        input.push_back(i->GetData());
    }
}

void PmergeMe::sortListRecursive(std::list<Node> &seq, const size_t pairSize)
{
    if (seq.size() <= 1) {
        return;
    }
    if (seq.size() == 2) {
        if (*(++seq.begin()) < *seq.begin()) {
            std::swap(*seq.begin(), *(++seq.begin()));
        }
        return;
    }

    std::list<Node> main;
    std::list<Node> losers;
    comparePairsList(seq, main, losers);

    sortListRecursive(main, pairSize * 2);

    if (seq.size() % 2 != 0) {
        losers.push_back(seq.back());
        main.push_back(Node(-1, NULL));
        main.back().Connect(losers.back());
    }
    insertList(main, pairSize);
    if (seq.size() % 2 != 0) {
        main.pop_back();
    }
    seq = main;
}

void PmergeMe::comparePairsList(std::list<Node> &seq, std::list<Node> &main,
                                std::list<Node> &losers)
{
    for (std::list<Node>::iterator i = seq.begin(); i != seq.end();
         std::advance(i, 2)) {
        if (i == --seq.end()) {
            break;
        }
        Node winner = *std::next(i, 1);
        Node loser = *i;
        if (i->GetData() > std::next(i, 1)->GetData()) {
            std::swap(winner, loser);
        }
        main.push_back(winner);
        losers.push_back(loser);
        main.back().Connect(losers.back());
    }
}

void PmergeMe::insertList(std::list<Node> &seq, const size_t pairSize)
{
    std::list<size_t> order;
    getOrderList(order, seq.size());

    size_t cnt = seq.size();
    for (std::list<size_t>::iterator i = order.begin(); i != order.end(); ++i) {
        assert(*i < seq.size());
        insertBatchList(order, i, seq, pairSize);
    }
    assert(seq.size() == 2 * cnt);
}

void PmergeMe::insertBatchList(std::list<size_t> &order,
                               std::list<size_t>::iterator k,
                               std::list<Node> &seq, const size_t pairSize)
{
    if (k == order.begin()) {
        seq.push_front(*seq.begin()->Disconnect(pairSize));
        updateOrderList(order, 0);
        return;
    }
    std::list<size_t>::iterator pre = std::next(k, -1);
    for (size_t i = *k; i > *pre; --i) {
        std::list<Node>::iterator cur = std::next(seq.begin(), i);
        Node *elem = cur->Disconnect(pairSize);
        if (elem == NULL) {
            continue;
        }
        std::list<Node>::iterator pos =
            std::lower_bound(seq.begin(), cur, *elem);
        const size_t insertedIdx = std::distance(seq.begin(), pos);
        seq.insert(pos, *elem);
        updateOrderList(order, insertedIdx);
        if (insertedIdx <= i) {
            ++i;
        }
    }
}

void PmergeMe::getOrderList(std::list<size_t> &seq, const size_t size)
{
    size_t prev2 = 1;
    size_t prev = 1;
    size_t cur = 1;
    do {
        seq.push_back(cur - 1);
        prev2 = prev;
        prev = cur;
        cur = prev2 * 2 + prev;
    } while (cur < size);
    seq.push_back(size - 1);
}

void PmergeMe::updateOrderList(std::list<size_t> &seq, const size_t pos)
{
    for (std::list<size_t>::iterator i = seq.begin(); i != seq.end(); ++i) {
        if (*i >= pos) {
            ++*i;
        }
    }
}