#include "cub.h"
#include "map.h"

int	**mcf_alloc(int height, int width)
{
	int	i;
	int	**arr;

	arr = malloc(sizeof(int *) * height);
	if (arr == NULL)
		return (NULL);
	arr[0] = malloc(sizeof(int) * height * width);
	if (arr[0] == NULL)
	{
		free(arr);
		return (NULL);
	}
	i = 1;
	while (i < height)
	{
		arr[i] = arr[i - 1] + width;
		++i;
	}
	return (arr);
}

int	mcf_clean(int fd, int ret)
{
	if (fd != -1)
		close(fd);
	return (ret);
}

int	mcf_is_in_range(t_cub *cub, int r, int c)
{
	int	h;
	int	w;

	h = cub->map->height;
	w = cub->map->width;
	return (r >= 0 && r < h && c >= 0 && c < w);
}

int	mcf_is_on_edge(t_cub *cub, int r, int c)
{
	int	h;
	int	w;

	h = cub->map->height;
	w = cub->map->width;
	return (r == 0 || r == h - 1 || c == 0 || c == w - 1);
}
