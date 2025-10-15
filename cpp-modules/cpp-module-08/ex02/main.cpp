/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/25 20:22:52 by gylim             #+#    #+#             */
/*   Updated: 2024/02/25 21:18:28 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "MutantStack.hpp"
#include <cassert>
#include <iostream>
#include <list>
#include <stack>

int main()
{
    {
        std::cout << "======= Mutant stack =======" << std::endl;
        MutantStack<int> mstack;
        mstack.push(5);
        mstack.push(17);
        std::cout << mstack.top() << std::endl;
        mstack.pop();
        std::cout << mstack.size() << std::endl;
        mstack.push(3);
        mstack.push(5);
        mstack.push(737); //[...]
        mstack.push(0);
        MutantStack<int>::iterator it = mstack.begin();
        MutantStack<int>::iterator ite = mstack.end();
        ++it;
        --it;
        while (it != ite) {
            std::cout << *it << std::endl;
            ++it;
        }
        std::stack<int> s(mstack);
        while (!s.empty() && !mstack.empty()) {
            assert(s.top() == mstack.top());
            s.pop();
            mstack.pop();
        }
        assert(s.empty());
        assert(mstack.empty());
    }
    {
        std::cout << "======= Doubly-linked list =======" << std::endl;
        std::list<int> mlist;
        mlist.push_back(5);
        mlist.push_back(17);
        std::cout << mlist.back() << std::endl;
        mlist.pop_back();
        std::cout << mlist.size() << std::endl;
        mlist.push_back(3);
        mlist.push_back(5);
        mlist.push_back(737); //[...]
        mlist.push_back(0);
        std::list<int>::iterator it = mlist.begin();
        std::list<int>::iterator ite = mlist.end();
        ++it;
        --it;
        while (it != ite) {
            std::cout << *it << std::endl;
            ++it;
        }
        std::stack<int, std::list<int> > s(mlist);
        while (!s.empty() && !mlist.empty()) {
            assert(s.top() == mlist.back());
            s.pop();
            mlist.pop_back();
        }
        assert(s.empty());
        assert(mlist.empty());
    }
    return 0;
}
