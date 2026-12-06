/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 14:17:45 by jose-cad          #+#    #+#             */
/*   Updated: 2026/02/12 14:18:35 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	draw_wall(t_cub *cub, unsigned int *dst, int stride, t_ray *ray);

void	draw_column(t_cub *cub, int x, t_ray *ray)
{
	unsigned int	*dst;
	int				stride;
	int				y;

	stride = cub->screen.line_len / 4;
	dst = (unsigned int *)cub->screen.addr + x;
	y = 0;
	while (y < ray->draw_start)
	{
		dst[y * stride] = cub->map.ceil_color;
		y++;
	}
	draw_wall(cub, dst, stride, ray);
	y = ray->draw_end;
	while (y < WIN_HEIGHT)
	{
		dst[y * stride] = cub->map.floor_color;
		y++;
	}
}

static void	draw_wall(t_cub *cub, unsigned int *dst, int stride, t_ray *ray)
{
	t_img			*tex;
	unsigned int	*src;
	int				tex_stride;
	int				tex_y;
	int				y;

	tex = &cub->map.textures[ray->tex_num];
	src = (unsigned int *)tex->addr + ray->tex_x;
	tex_stride = tex->line_len / 4;
	y = ray->draw_start;
	while (y < ray->draw_end)
	{
		tex_y = (int)ray->tex_pos;
		if (tex_y >= tex->height)
			tex_y = tex->height - 1;
		ray->tex_pos += ray->step;
		dst[y * stride] = src[tex_y * tex_stride];
		y++;
	}
}
