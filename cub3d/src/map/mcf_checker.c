#include "cub.h"
#include "map.h"

static void	mcf_move(int i, int r, int c, int arr[])
{
	int	dy[4];
	int	dx[4];

	dy[0] = 1;
	dy[1] = 0;
	dy[2] = 0;
	dy[3] = -1;
	dx[0] = 0;
	dx[1] = -1;
	dx[2] = 1;
	dx[3] = 0;
	arr[0] = dy[i] + r;
	arr[1] = dx[i] + c;
}

/* arr[0]: ny, arr[1]: nx */
static int	mcf_is_invalid(t_cub *cub, int **vis, int r, int c)
{
	int	i;
	int	arr[2];
	int	invalid;

	vis[r][c] = 1;
	invalid = 0;
	i = 0;
	while (i < 4)
	{
		mcf_move(i, r, c, arr);
		if (mcf_is_in_range(cub, arr[0], arr[1]) && !vis[arr[0]][arr[1]])
		{
			if (cub->map->data[arr[0]][arr[1]] == 0)
			{
				if (mcf_is_on_edge(cub, arr[0], arr[1]))
					return (1);
				invalid |= mcf_is_invalid(cub, vis, arr[0], arr[1]);
			}
			else if (cub->map->data[arr[0]][arr[1]] == 2)
				return (1);
		}
		++i;
	}
	return (invalid);
}

static int	mcf_checker_search(t_cub *cub, int **vis)
{
	int	i;
	int	j;

	i = 0;
	while (i < cub->map->height)
	{
		j = 0;
		while (j < cub->map->width)
		{
			if (!vis[i][j] && !mcf_is_on_edge(cub, i, j)
			&& cub->map->data[i][j] == 0)
			{
				if (mcf_is_invalid(cub, vis, i, j))
					return (0);
			}
			++j;
		}
		++i;
	}
	return (1);
}

int	mcf_checker(t_cub *cub)
{
	int	ret;
	int	**vis;

	ret = 1;
	vis = mcf_alloc(cub->map->height, cub->map->width);
	if (vis == NULL)
		return (0);
	ft_memset(vis[0], 0, sizeof(int) * cub->map->height * cub->map->width);
	if (!mcf_checker_search(cub, vis))
		ret = 0;
	free(vis[0]);
	free(vis);
	return (ret);
}
