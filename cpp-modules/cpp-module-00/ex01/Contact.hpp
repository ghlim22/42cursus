#pragma once
#ifndef CONTACT_HPP
#define CONTACT_HPP

namespace ft
{
    class Contact
    {
    public:
        Contact();
        ~Contact();
        const std::string &GetFirstName() const;
        void SetFirstName(const std::string &firstName);
        const std::string &GetLastName() const;
        void SetLastName(const std::string &lastName);
        const std::string &GetNickname() const;
        void SetNickname(const std::string &nickname);
        const std::string &GetPhoneNumber() const;
        void SetPhoneNumber(const std::string &phoneNumber);
        const std::string &GetSecret() const;
        void SetSecret(const std::string &secret);
    private:
        std::string mFirstName;
        std::string mLastName;
        std::string mNickname;
        std::string mPhoneNumber;
        std::string mSecret;
    };
} // namespace ft

#endif /* CONTACT_HPP */
