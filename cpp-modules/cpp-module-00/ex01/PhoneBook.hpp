#pragma once
#ifndef PHONEBOOK_HPP
#define PHONEBOOK_HPP

#include "Contact.hpp"

namespace ft
{
    enum eSize
    {
        PHONE_BOOK_MAX_SIZE = 8
    };

    class PhoneBook
    {
    public:
        PhoneBook(void);
        ~PhoneBook(void);
        void AddContact(void);
        void Search(void) const;
        static void trim(std::string &str);
        static bool is_printable(std::string &str);

    private:
        int mCursor;
        ft::Contact mContactsData[PHONE_BOOK_MAX_SIZE];
    };

} // namespace ft

#endif /* PHONEBOOK_HPP*/
