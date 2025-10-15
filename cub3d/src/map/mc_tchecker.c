#include "cub.h"
#include "map.h"

int	tc_clean(char **s, int ret)
{
	int	i;

	i = 0;
	while (s[i])
	{
		free(s[i]);
		++i;
	}
	free(s);
	return (ret);
}

static int	tc_get_id(char *id)
{
	int		i;
	char	*arr[6];

	if (id == NULL)
		return (-1);
	arr[0] = "NO";
	arr[1] = "SO";
	arr[2] = "EA";
	arr[3] = "WE";
	arr[4] = "F";
	arr[5] = "C";
	i = 0;
	while (i < 6)
	{
		if (!ft_strncmp(arr[i], id, ft_strlen(id)))
			return (i);
		++i;
	}
	return (-1);
}

static int	tc_store_info(t_cub *cub, const char *info, int id)
{
	char	*copy;

	copy = ft_strdup(info);
	if (copy == NULL)
		return (0);
	if (id == TID_F)
		cub->t_info->floor = copy;
	else if (id == TID_C)
		cub->t_info->ceiling = copy;
	else
		cub->t_info->texture_paths[id] = copy;
	return (1);
}

int	mc_tchecker(t_cub *cub, const char *line, int id_cnt[], int *cnt)
{
	char	**s;
	int		id;

	s = ft_split2(line, WHITESPACE);
	if (s == NULL)
		return (0);
	if (s[0] == NULL || s[1] == NULL || s[2] != NULL)
		return (tc_clean(s, 0));
	id = tc_get_id(s[0]);
	if (id == -1)
		return (tc_clean(s, 0));
	++id_cnt[id];
	if (id_cnt[id] != 1)
		return (tc_clean(s, 0));
	if (!tc_store_info(cub, s[1], id))
		return (tc_clean(s, 0));
	++*cnt;
	return (tc_clean(s, 1));
}
