#ifndef CUB_H
#define CUB_H

#include "../libft/includes/libft.h"
#include <math.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>

// (dir_x, dir_y)
//NORTH => (-1, 0)
//SOUTH => (1, 0)
//WEST => (0, -1)
//EAST => (0, 1)

enum e_direction
{
    NORTH,
    SOUTH,
    EAST,
    WEST
};

enum e_key
{
	KEY_A = 0,
	KEY_S = 1,
	KEY_D = 2,
	KEY_W = 13,
	KEY_ESC = 53
};

enum e_event
{
	ON_KEYDOWN = 2,
	ON_KEYUP = 3,
	ON_MOUSEDOWN = 4,
	ON_MOUSEUP = 5,
	ON_MOUSEMOVE = 6,
	ON_EXPOSE = 12,
	ON_DESTROY = 17
};

enum e_rgb
{
	E_RGB_R,
	E_RGB_G,
	E_RGB_B
};

typedef struct s_texture_info
{
    char    *texture_paths[4];
    char    *floor;
    char    *ceiling;
	// e_rgb
	// [0]: R, [1]: G, [2]: B
	int		floor_rgb[3];
	int		ceiling_rgb[3];
	int		f_trgb;
	int		c_trgb;
}               t_texture_info;

typedef struct s_map
{
    int		**data;
    int		width;
    int		height;
}               t_map;

typedef struct	s_player
{
	double	pos_x;
	double	pos_y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
}				t_player;

typedef struct  s_cub
{
	t_map			*map;
	t_player		*player;
	t_texture_info	*t_info;
	int				skip;
}               t_cub;

/* ARGS */

int	args_checker(int ac, char *av[]);

/* CUB */

t_cub	*new_cub(void);

/* MAP */

int map_parser(t_cub *cub, int ac, char *av[]);

/* TEXTURE INFO */

int tc_clean(char** s, int ret);

t_texture_info	*new_tinfo(void);

#endif /* CUB_H */
