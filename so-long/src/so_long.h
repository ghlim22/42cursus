/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/27 15:44:55 by gylim             #+#    #+#             */
/*   Updated: 2023/06/15 17:36:28 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H
# define PROGRAM_NAME ("so_long")
# define UNIT_SIZE (32)

/* structs */

/*
 * depth: bits per pixel
 * len: line length
 */
typedef struct s_img
{
	void	*id;
	char	*addr;
	int		depth;
	int		len;
	int		endian;
	int		height;
	int		width;
}	t_img;

typedef struct s_data
{
	void	*mlx;
	void	*win;
	int		x;
	int		y;
}	t_data;

typedef struct s_frame
{
	t_data	*data;
	t_img	*img;
}	t_frame;

typedef struct s_element
{
	t_img	img;
	int		x;
	int		y;
	int		cnt;
}	t_element;

typedef struct s_map
{
	char		**arr;
	int			width;
	int			height;
	int			mv;
	t_element	player;
	t_element	door;
	t_element	col;
	t_img		wall;
	t_img		floor;
	void		*mlx;
	void		*win;
	int			exit_cnt;
	int			col_cnt;
}	t_map;

/* enums */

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

/* exit */
void	exit_with_perr(void);
void	exit_program(t_map *map, int exit_status);
int		exit_program2(t_map *map);

/* map */
int		build_map(t_map *map);
int		open_map(char *path, t_map *map);

/* move */
int		move(int keycode, t_map *map);

/* render */
int		render(t_map *map);
void	render_background(t_map *map);

/* utils */
int		destroy_arr(char **arr, int ret);
int		destroy_arr_str(char **arr, char *str, int ret);

#endif