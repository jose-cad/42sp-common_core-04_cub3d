/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 13:57:21 by jose-cad          #+#    #+#             */
/*   Updated: 2026/02/12 13:58:09 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "structs.h"
# include "libft.h"
# include "mlx.h"
# include <fcntl.h>
# include <unistd.h>
# include <math.h>
# include <sys/time.h>

# define ERR_ARGS "Error\nInvalid number of arguments\n"
# define ERR_EXT "Error\nInvalid file extension\n"
# define ERR_FILE "Error\nCannot open file\n"
# define ERR_MALLOC "Error\nMalloc failed\n"
# define ON_DESTROY 17
# define ON_KEYPRESS 2
# define ON_KEYRELEASE 3
# define KEY_A 97
# define KEY_D 100
# define KEY_ESC 65307
# define KEY_LEFT 65361
# define KEY_RIGHT 65363
# define KEY_S 115
# define KEY_W 119
# define WIN_HEIGHT 600
# define WIN_WIDTH 800
# define MOVE_SPEED 3.0
# define ROT_SPEED_KEYS 2.5
# define MAX_FRAME_TIME 0.05
# define COLLISION_DIST 0.3

int		add_line_to_list(t_list **map_lines, char *line);
void	calc_step(t_cub *cub, t_ray *ray);
void	calc_wall_height(t_cub *cub, t_ray *ray);
int		check_args(int argc, char **argv);
int		check_walls(t_map *map);
void	cleanup_cub(t_cub *cub);
int		cleanup_cub_return(t_cub *cub);
void	cleanup_map_lines(t_list **map_lines);
int		cleanup_parse_error(t_cub *cub, t_list **map_lines);
int		close_window(t_cub *cub);
char	**convert_list_to_array(t_list *map_lines, t_map *map);
char	**copy_grid_padded(t_map *map);
void	draw_column(t_cub *cub, int x, t_ray *ray);
void	error_exit_cleanup(t_cub *cub, char *msg);
void	free_grid(char **grid);
int		has_open_on_edges(char **grid, int width, int height);
void	init_cub(t_cub *cub);
void	init_map(t_map *map);
void	init_player(t_cub *cub);
void	init_ray(t_cub *cub, t_ray *ray, int x);
void	init_textures(t_cub *cub);
int		is_player(char c);
int		is_valid_char(char c);
int		key_press(int keycode, t_cub *cub);
int		key_release(int keycode, t_cub *cub);
int		keys_held(t_keys *keys);
int		mark_adjacent_cells(t_flood_params *params, int x, int y);
void	move_player(t_cub *cub, double dx, double dy);
int		parse_cub_file(char *file, t_cub *cub);
int		parse_line(char *line, t_cub *cub);
int		parse_rgb(char *line);
void	perform_dda(t_cub *cub, t_ray *ray);
void	process_keys(t_cub *cub, double dt);
int		raycast(t_cub *cub);
int		read_map(int fd, char *first_line, t_cub *cub, t_list **map_lines);
int		read_remaining_lines(int fd, t_list **map_lines);
int		render_frame(t_cub *cub);
int		render_loop(t_cub *cub);
void	rotate_player(t_cub *cub, double rot_speed);
void	select_texture(t_cub *cub, t_ray *ray);
void	start_loop(t_cub *cub);
int		validate_map(t_map *map);

#endif
