#include <ctime>
#include <iomanip>
#include <iostream>
#include "Account.hpp"

int Account::_nbAccounts = 0;
int Account::_totalAmount = 0;
int Account::_totalNbDeposits = 0;
int Account::_totalNbWithdrawals = 0;

Account::Account(void)
{
}

Account::Account(int initial_deposit)
	: _accountIndex(_nbAccounts),
	  _amount(initial_deposit),
	  _nbDeposits(0),
	  _nbWithdrawals(0)
{
	Account::_totalAmount += _amount;
	Account::_nbAccounts++;
	Account::_displayTimestamp();
	std::cout << "index:" << _accountIndex << ';'
			  << "amount:" << _amount << ';'
			  << "created" << std::endl;
}

Account::~Account(void)
{
	Account::_totalAmount -= _amount;
	Account::_displayTimestamp();
	std::cout << "index:" << _accountIndex << ';'
			  << "amount:" << _amount << ";closed" << std::endl;
}

int Account::getNbAccounts(void)
{
	return Account::_nbAccounts;
}

int Account::getTotalAmount(void)
{
	return Account::_totalAmount;
}

int Account::getNbDeposits(void)
{
	return Account::_totalNbDeposits;
}

int Account::getNbWithdrawals(void)
{
	return Account::_totalNbWithdrawals;
}

void Account::displayAccountsInfos(void)
{
	Account::_displayTimestamp();
	std::cout << "accounts:" << Account::getNbAccounts() << ';'
			  << "total:" << Account::getTotalAmount() << ';'
			  << "deposits:" << Account::getNbDeposits() << ';'
			  << "withdrawals:" << Account::getNbWithdrawals() << std::endl;
}

void Account::makeDeposit(int deposit)
{
	Account::_displayTimestamp();
	Account::_nbDeposits++;
	Account::_totalNbDeposits++;
	std::cout << "index:" << _accountIndex << ';'
			  << "p_amount:" << _amount << ';'
			  << "deposit:" << deposit << ';'
			  << "amount:" << _amount + deposit << ';'
			  << "nb_deposits:" << _nbDeposits << std::endl;
	Account::_amount += deposit;
	Account::_totalAmount += deposit;
}

bool Account::makeWithdrawal(int withdrawal)
{
	Account::_displayTimestamp();
	if (this->checkAmount() < withdrawal)
	{
		std::cout << "index:" << _accountIndex << ';'
				  << "p_amount:" << _amount << ';'
				  << "withdrawal:refused" << std::endl;
		return false;
	}
	this->_nbWithdrawals++;
	this->_totalNbWithdrawals++;
	std::cout << "index:" << _accountIndex << ';'
			  << "p_amount:" << _amount << ';'
			  << "withdrawal:" << withdrawal << ';'
			  << "amount:" << _amount - withdrawal << ';'
			  << "nb_withdrawals:" << _nbWithdrawals << std::endl;
	this->_amount -= withdrawal;
	this->_totalAmount -= withdrawal;
	return true;
}

int Account::checkAmount(void) const
{
	return this->_amount;
}

void Account::displayStatus(void) const
{
	Account::_displayTimestamp();
	std::cout << "index:" << _accountIndex << ';'
			  << "amount:" << _amount << ';'
			  << "deposits:" << _nbDeposits << ';'
			  << "withdrawals:" << _nbWithdrawals << std::endl;
}

void Account::_displayTimestamp(void)
{
	std::time_t curr_time = std::time(NULL);
	std::tm *curr_time_local = std::localtime(&curr_time);
	std::cout << "[" << curr_time_local->tm_year + 1900
			  << std::setw(2) << std::setfill('0') << std::right << curr_time_local->tm_mon + 1
			  << std::setw(2) << std::setfill('0') << std::right << curr_time_local->tm_mday << "_"
			  << std::setw(2) << std::setfill('0') << std::right << curr_time_local->tm_hour
			  << std::setw(2) << std::setfill('0') << std::right << curr_time_local->tm_min
			  << std::setw(2) << std::setfill('0') << std::right << curr_time_local->tm_sec
			  << "] ";
}
