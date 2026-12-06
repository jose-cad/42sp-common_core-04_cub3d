/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 14:01:31 by jose-cad          #+#    #+#             */
/*   Updated: 2026/02/12 14:01:57 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	close_window(t_cub *cub)
{
	cleanup_cub(cub);
	exit(0);
	return (0);
}

int	key_press(int keycode, t_cub *cub)
{
	if (keycode == KEY_ESC)
		close_window(cub);
	if (keycode == KEY_W)
		cub->keys.w = 1;
	if (keycode == KEY_S)
		cub->keys.s = 1;
	if (keycode == KEY_A)
		cub->keys.a = 1;
	if (keycode == KEY_D)
		cub->keys.d = 1;
	if (keycode == KEY_LEFT)
		cub->keys.left = 1;
	if (keycode == KEY_RIGHT)
		cub->keys.right = 1;
	if (keys_held(&cub->keys))
		start_loop(cub);
	return (0);
}

int	key_release(int keycode, t_cub *cub)
{
	if (keycode == KEY_W)
		cub->keys.w = 0;
	if (keycode == KEY_S)
		cub->keys.s = 0;
	if (keycode == KEY_A)
		cub->keys.a = 0;
	if (keycode == KEY_D)
		cub->keys.d = 0;
	if (keycode == KEY_LEFT)
		cub->keys.left = 0;
	if (keycode == KEY_RIGHT)
		cub->keys.right = 0;
	return (0);
}

void	process_keys(t_cub *cub, double dt)
{
	double	step;

	step = MOVE_SPEED * dt;
	if (cub->keys.w)
		move_player(cub, cub->player.dir_x * step, cub->player.dir_y * step);
	if (cub->keys.s)
		move_player(cub, -cub->player.dir_x * step,
			-cub->player.dir_y * step);
	if (cub->keys.a)
		move_player(cub, -cub->player.plane_x * step,
			-cub->player.plane_y * step);
	if (cub->keys.d)
		move_player(cub, cub->player.plane_x * step,
			cub->player.plane_y * step);
	if (cub->keys.left)
		rotate_player(cub, -ROT_SPEED_KEYS * dt);
	if (cub->keys.right)
		rotate_player(cub, ROT_SPEED_KEYS * dt);
}

int	keys_held(t_keys *keys)
{
	return (keys->w || keys->s || keys->a || keys->d
		|| keys->left || keys->right);
}
