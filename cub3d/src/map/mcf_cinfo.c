#include "cub.h"
#include "map.h"

static void	mcf_insert_trgb(int	*dst, int rgb[3])
{
	int	r;
	int	g;
	int	b;

	r = rgb[E_RGB_R];
	g = rgb[E_RGB_G];
	b = rgb[E_RGB_B];
	*dst = (r << 16 | g << 8 | b);
}

static int	mcf_is_valid_num(char *str)
{
	int	i;

	i = 0;
	while (str[i] != '\0')
	{
		if (!(str[i] >= '0' && str[i] <= '9'))
			return (0);
		++i;
	}
	return (1);
}

/* check if consecutive commas exist */
static int	mcf_is_valid_info(char *str)
{
	int	i;
	int	comma_cnt;

	comma_cnt = 0;
	i = 0;
	while (str[i])
	{
		if (str[i] == ',')
			++comma_cnt;
		++i;
	}
	if (comma_cnt != 2)
		return (0);
	return (1);
}

static int	mcf_get_rgb(int arr[], char *info)
{
	int			i;
	long long	num;
	char		**s;

	if (!mcf_is_valid_info(info))
		return (0);
	s = ft_split(info, ',');
	if (s == NULL)
		return (0);
	if (s[0] == NULL || s[1] == NULL || s[2] == NULL || s[3] != NULL)
		return (tc_clean(s, 0));
	i = 0;
	while (i < 3)
	{
		if (!mcf_is_valid_num(s[i]))
			return (0);
		num = ft_atoll(s[i]);
		if (!(num >= 0 && num <= 255))
			return (tc_clean(s, 0));
		arr[i] = num;
		++i;
	}
	return (tc_clean(s, 1));
}

int	mcf_cinfo_checker(t_cub *cub)
{
	if (!mcf_get_rgb(cub->t_info->floor_rgb, cub->t_info->floor))
		return (0);
	if (!mcf_get_rgb(cub->t_info->ceiling_rgb, cub->t_info->ceiling))
		return (0);
	mcf_insert_trgb(&cub->t_info->f_trgb, cub->t_info->floor_rgb);
	mcf_insert_trgb(&cub->t_info->c_trgb, cub->t_info->ceiling_rgb);
	return (1);
}
