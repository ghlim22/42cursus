#include <iostream>
#include "Contact.hpp"

ft::Contact::Contact()
{
}

ft::Contact::~Contact()
{
}

void ft::Contact::SetFirstName(const std::string& firstName)
{
    this->mFirstName = firstName;
}

const std::string& ft::Contact::GetFirstName() const
{
    return this->mFirstName;
}

void ft::Contact::SetLastName(const std::string& lastName)
{
    this->mLastName = lastName;
}

const std::string& ft::Contact::GetLastName() const
{
    return this->mLastName;
}

void ft::Contact::SetNickname(const std::string& nickname)
{
    this->mNickname = nickname;
}

const std::string& ft::Contact::GetNickname() const
{
    return this->mNickname;
}

void ft::Contact::SetPhoneNumber(const std::string& phoneNumber)
{
    this->mPhoneNumber = phoneNumber;
}

const std::string& ft::Contact::GetPhoneNumber() const
{
    return this->mPhoneNumber;
}

void ft::Contact::SetSecret(const std::string& secret)
{
    this->mSecret = secret;
}

const std::string& ft::Contact::GetSecret() const
{
    return this->mSecret;
}
