/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 14:07:12 by jose-cad          #+#    #+#             */
/*   Updated: 2026/02/12 14:07:31 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static long	now_us(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000000L + tv.tv_usec);
}

int	render_frame(t_cub *cub)
{
	raycast(cub);
	mlx_put_image_to_window(cub->mlx, cub->win, cub->screen.img, 0, 0);
	return (0);
}

int	render_loop(t_cub *cub)
{
	long	now;
	double	dt;

	now = now_us();
	dt = (now - cub->last_frame) / 1000000.0;
	if (dt > MAX_FRAME_TIME)
		dt = MAX_FRAME_TIME;
	cub->last_frame = now;
	process_keys(cub, dt);
	render_frame(cub);
	if (!keys_held(&cub->keys))
	{
		mlx_loop_hook(cub->mlx, NULL, NULL);
		cub->loop_on = 0;
	}
	return (0);
}

void	start_loop(t_cub *cub)
{
	if (cub->loop_on)
		return ;
	cub->last_frame = now_us();
	cub->loop_on = 1;
	mlx_loop_hook(cub->mlx, render_loop, cub);
}
