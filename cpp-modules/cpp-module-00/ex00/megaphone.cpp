#include <iostream>

namespace ft
{
	void convert_to_upper(std::string &str)
	{
		const int len = str.length();
		for (int i = 0; i < len; ++i)
			str[i] = static_cast<char>(::toupper(str[i]));
	}
} // namespace ft

int main(int ac, char *av[])
{
    std::string s;

    if (ac == 1)
    {
		std::cout << "* LOUD AND UNBEARABLE FEEDBACK NOISE *" << std::endl;
		return (0);
	}
    for (int i = 1; i < ac; ++i)
	{
        s.append(av[i]);
	}
	ft::convert_to_upper(s);
    std::cout << s << std::endl;

    return (0);
}
