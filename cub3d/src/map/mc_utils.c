#include "cub.h"
#include "map.h"

int	mc_is_blank(const char *s)
{
	while (*s)
	{
		// if (!(*s == ' ' || *s == '\n'))
		// 	return (0);
		if (!mc_check_set(*s, WHITESPACE))
			return (0);
		++s;
	}
	return (1);
}

int	mc_check_set(char c, const char *set)
{
	while (*set)
	{
		if (c == *set)
			return (1);
		set++;
	}
	return (0);
}

int	mc_has_eol(const char *s)
{
	while (*s)
	{
		if ('\n' == *s)
			return (1);
		s++;
	}
	return (0);
}

int	mc_clean(int fd, int ret)
{
	if (fd == -1)
		return (ret);
	close(fd);
	return (ret);
}
