/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 14:18:05 by jose-cad          #+#    #+#             */
/*   Updated: 2026/02/12 14:18:17 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static double	frame_time(t_cub *cub)
{
	struct timeval	tv;
	long			now;
	double			dt;

	gettimeofday(&tv, NULL);
	now = tv.tv_sec * 1000000L + tv.tv_usec;
	dt = (now - cub->last_frame) / 1000000.0;
	cub->last_frame = now;
	if (dt > MAX_FRAME_TIME)
		dt = MAX_FRAME_TIME;
	return (dt);
}

int	render_loop(t_cub *cub)
{
	process_keys(cub, frame_time(cub));
	update_door_animation(cub);
	raycast(cub);
	render_sprites(cub);
	render_minimap(cub);
	mlx_put_image_to_window(cub->mlx, cub->win, cub->screen.img, 0, 0);
	return (0);
}
