#include "cub.h"
#include "libft.h"
#include <stdlib.h>

void	destroy_tinfo(t_cub *c)
{
	int	i;

	i = 0;
	if (c->t_info->ceiling)
		free(c->t_info->ceiling);
	if (c->t_info->floor)
		free(c->t_info->floor);
	i = 0;
	while (i < 4)
	{
		if (c->t_info->texture_paths[i])
			free(c->t_info->texture_paths[i]);
		++i;
	}
	free(c->t_info);
}

void	destroy_cub(t_cub *c)
{
	if (c->map)
	{
		if (c->map->data)
		{
			free(c->map->data[0]);
			free(c->map->data);
		}
		free(c->map);
	}
	if (c->player)
		free(c->player);
	if (c->t_info)
	{
	}
	free(c);
}

t_cub	*new_cub(void)
{
	t_cub	*ret;

	ret = malloc(sizeof(t_cub));
	if (ret == NULL)
		return (NULL);
	ft_memset(ret, 0, sizeof(t_cub));
	ret->map = malloc(sizeof(t_map));
	if (ret->map)
		ft_memset(ret->map, 0, sizeof(t_map));
	ret->player = malloc(sizeof(t_player));
	if (ret->player)
		ft_memset(ret->player, 0, sizeof(t_player));
	ret->t_info = malloc(sizeof(t_texture_info));
	if (ret->t_info)
		ft_memset(ret->t_info, 0, sizeof(t_texture_info));
	if (!ret->map || !ret->player || !ret->t_info)
	{
		destroy_cub(ret);
		return (NULL);
	}
	return (ret);
}
