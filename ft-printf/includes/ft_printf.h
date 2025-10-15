/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/12/26 17:14:44 by gylim             #+#    #+#             */
/*   Updated: 2023/01/05 17:01:07 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H

# define FT_PRINTF_H

# include <stddef.h>

# define HEX_UPPER ("0123456789ABCDEF")
# define HEX_LOWER ("0123456789abcdef")
# define DECIMAL ("0123456789")
# define NULL_PROMPT ("(null)")
# define ERROR (-1)
# define TRUE (1)
# define DEC_INT_MAX (10)
# define HEX_INT_MAX (8)
# define HEX_LONG_MAX (16)
# define NIBBLE (4)

int		ft_printf(const char *str, ...);
int		ft_write(int fd, const void *buf, size_t count);
int		print_addr(void *addr);
int		print_char(char ch);
int		print_hex(unsigned int nbr, char *base);
int		print_nbr(int nbr);
int		print_str(char *str);
int		print_uint(unsigned int nbr);

#endif
