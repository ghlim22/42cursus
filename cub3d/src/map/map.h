#ifndef MAP_H
# define MAP_H

# define WHITESPACE "\b\t\n\v\f\r "
# define WHITESPACE_AND_COMMA "\b\t\n\v\f\r ,"
# define MAP_ELEMENT_SET "\b\t\n\v\f\r 01NWSE"
# define PLAYER_POSITION_SET "NWSE"

/* Texture ID */
enum					e_tid
{
	TID_NO,
	TID_SO,
	TID_EA,
	TID_WE,
	TID_F,
	TID_C
};

struct					s_cub;
typedef struct s_cub	t_cub;

/* MAP CHECKER */
int						map_checker(t_cub *c, char *path);
int						mc_get_size(t_cub *c, int fd);

/* MAP CHECKER - TEXTURE CHECKER */
int						mc_tchecker(t_cub *cub, const char *line, int id_cnt[], int *cnt);
int						tc_clean(char **s, int ret);

/* MAP CHECKER UTILS */
int						mc_is_blank(const char *s);
int						mc_check_set(char c, const char *set);
int						mc_has_eol(const char *s);
int						mc_clean(int fd, int ret);

/* MAP CONFIGURATOR */
int						mcf_checker(t_cub *cub);
int						map_configurator(t_cub *c, char *path);
int						mcf_cinfo_checker(t_cub *cub);
int						mcf_set_data(t_cub *c, int fd);

/* MAP CONFIGURATOR UTILS */
int						**mcf_alloc(int height, int width);
int						mcf_clean(int fd, int ret);
int						mcf_is_in_range(t_cub *cub, int r, int c);
int						mcf_is_on_edge(t_cub *cub, int r, int c);

#endif /* MAP_H */
