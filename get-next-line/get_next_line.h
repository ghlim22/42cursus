/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/12/26 15:12:00 by gylim             #+#    #+#             */
/*   Updated: 2023/01/04 18:49:05 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H

# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE (1024)
# elif BUFFER_SIZE < 1
#  error Buffer size must be at least 1.
# endif

char	*get_next_line(int fd);
char	*duplicate(const char *src);
char	*split(char **storage);
int		append(char **original, char *addition);

#endif
