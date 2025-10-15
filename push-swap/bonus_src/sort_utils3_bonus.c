/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_utils3_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/27 09:45:33 by gylim             #+#    #+#             */
/*   Updated: 2023/06/27 10:20:14 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

/*
 * get the length of a string except linefeed character.
 */
size_t	get_len(const char *s)
{
	size_t	len;

	len = 0;
	while (s[len] && s[len] != '\n')
		len++;
	return (len);
}

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t			i;
	unsigned char	*p1;
	unsigned char	*p2;

	p1 = (unsigned char *)s1;
	p2 = (unsigned char *)s2;
	i = 0;
	while (i < n)
	{
		if (!p1[i] || !p2[i] || p1[i] != p2[i])
			return (p1[i] - p2[i]);
		i++;
	}
	return (0);
}

static size_t	ft_strlen(const char *s)
{
	size_t	len;

	len = 0;
	while (*s)
	{
		len++;
		s++;
	}
	return (len);
}

static void	*ft_memcpy(void *dst, const void *src, size_t n)
{
	size_t			i;
	unsigned char	*to;
	unsigned char	*from;

	if (!dst && !src)
		return (NULL);
	if (n == 0 || dst == src)
		return (dst);
	i = 0;
	to = (unsigned char *)dst;
	from = (unsigned char *)src;
	while (i < n)
	{
		to[i] = from[i];
		i++;
	}
	return (dst);
}

char	*ft_strdup(const char *s1)
{
	int		len;
	char	*res;

	res = NULL;
	len = ft_strlen(s1);
	res = malloc((len + 1) * sizeof(char));
	if (!res)
	{
		return (NULL);
	}
	ft_memcpy(res, s1, len);
	res[len] = '\0';
	return (res);
}
