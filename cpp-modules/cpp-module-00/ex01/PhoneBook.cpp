#include <cstdio>
#include <cctype>
#include <stdio.h>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include "PhoneBook.hpp"

static const char *INPUT_PROMPT[5] = {
	"Enter first name: ",
	"Enter last name: ",
	"Enter nickname: ",
	"Enter phone number: ",
	"Enter his/her darkest secret: "};

static void (ft::Contact::*const SET_FIELD_PTR[5])(const std::string &input) = {
	&ft::Contact::SetFirstName,
	&ft::Contact::SetLastName,
	&ft::Contact::SetNickname,
	&ft::Contact::SetPhoneNumber,
	&ft::Contact::SetSecret};

static const char *FIELD_LINE[5] = {
	"FIRST NAME: ",
	"LAST NAME: ",
	"NICKNAME: ",
	"PHONE NUMBER: ",
	"DARKEST SECRET: "};

static const std::string &(ft::Contact::*const GET_FIELD_PTR[5])(void) const = {
	&ft::Contact::GetFirstName,
	&ft::Contact::GetLastName,
	&ft::Contact::GetNickname,
	&ft::Contact::GetPhoneNumber,
	&ft::Contact::GetSecret};

static const int NB_FIELDS = 5;

ft::PhoneBook::PhoneBook(void) : mCursor(-1)
{
}

ft::PhoneBook::~PhoneBook(void)
{
}

void ft::PhoneBook::trim(std::string &str)
{
	std::size_t found = str.find_first_not_of(" \f\v\t\n\r");
	if (found != std::string::npos)
	{
		str.erase(0, found);
	}
	else
	{
		str.clear();
		return;
	}
	found = str.find_last_not_of(" \f\v\t\n\r");
	if (found != std::string::npos)
	{
		str.erase(found + 1);
	}
}

bool ft::PhoneBook::is_printable(std::string &str)
{
	const int LEN = str.length();

	for (int i = 0; i < LEN; ++i)
	{
		if (!std::isprint(str[i]))
			return false;
	}
	return true;
}

void ft::PhoneBook::AddContact(void)
{
	const int INDEX = (++mCursor) % ft::PHONE_BOOK_MAX_SIZE;

	for (int i = 0; i < NB_FIELDS; ++i)
	{
		while (true)
		{
			std::string str;
			std::cout << INPUT_PROMPT[i];
			std::getline(std::cin, str);
			if (std::cin.eof())
			{
				std::cin.clear();
				clearerr(stdin);
				std::cout << std::endl;
				continue;
			}
			if (!is_printable(str))
				continue;
			ft::PhoneBook::trim(str);
			if (str.length() == 0)
				continue;
			(mContactsData[INDEX].*SET_FIELD_PTR[i])(str);
			break;
		}
	}
}

void ft::PhoneBook::Search(void) const
{
	if (mCursor == -1)
	{
		std::cout << "No contact information" << std::endl;
		return;
	}
	std::cout << std::setw(10) << std::setfill(' ') << std::right << "INDEX";
	std::cout << "|";
	std::cout << std::setw(10) << std::right << "FIRST NAME";
	std::cout << "|";
	std::cout << std::setw(10) << std::right << "LAST NAME";
	std::cout << "|";
	std::cout << std::setw(10) << std::right << "NICKNAME";
	std::cout << std::endl;

	int limit = (mCursor < PHONE_BOOK_MAX_SIZE) ? mCursor : PHONE_BOOK_MAX_SIZE - 1;
	for (int i = 0; i <= limit; ++i)
	{
		std::cout << std::setw(10) << std::setfill(' ') << std::right << i + 1;
		for (int j = 0; j < 3; ++j)
		{
			std::cout << '|';
			if ((this->mContactsData[i].*GET_FIELD_PTR[j])().length() > 10)
				std::cout << std::setw(10) << std::setfill('.') << std::left << (this->mContactsData[i].*GET_FIELD_PTR[j])().substr(0, 9);
			else
				std::cout << std::setw(10) << std::setfill(' ') << std::right << (this->mContactsData[i].*GET_FIELD_PTR[j])();
		}
		std::cout << std::endl;
	}

	int index = 0;
	std::string userInput;
	std::cout << "Enter index >> ";
	std::getline(std::cin, userInput);
	ft::PhoneBook::trim(userInput);
	std::stringstream userInputStream(userInput);
	userInputStream >> index;
	if (userInputStream.fail() || userInput.length() > 1)
	{
		std::cout << "Invalid input" << std::endl;
		return;
	}
	index--;
	if (index < 0 || index >= PHONE_BOOK_MAX_SIZE || index > mCursor)
	{
		std::cout << "You entered an index that is out of range." << std::endl;
		return;
	}
	std::cout << std::endl;
	for (int i = 0; i < 5; ++i)
	{

		std::cout << std::setw(16) << std::setfill(' ') << std::left << FIELD_LINE[i];
		std::cout << (this->mContactsData[index].*GET_FIELD_PTR[i])() << std::endl;
	}
	std::cout << std::endl;
}