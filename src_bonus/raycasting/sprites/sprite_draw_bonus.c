/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_draw_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 14:17:41 by jose-cad          #+#    #+#             */
/*   Updated: 2026/02/12 14:18:42 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	put_sprite_pixel(t_cub *cub, t_img *tex, t_sprite_draw *sd);

void	render_sprites(t_cub *cub)
{
	t_sprite_calc	sc;
	t_sprite_draw	sd;
	t_img			*tex;
	int				i;

	sort_sprites(cub);
	i = 0;
	while (i < cub->map.num_sprites)
	{
		calc_sprite_transform(cub, &sc, &cub->map.sprites[i]);
		if (sc.transform_y > SPRITE_MIN_DEPTH)
		{
			calc_sprite_screen(&sc, &sd);
			sd.depth = sc.transform_y;
			tex = &cub->map.sprite_frames[update_animation_frame()];
			draw_sprite(cub, &sd, tex);
		}
		i++;
	}
	if (cub->map.has_exit)
		render_exit(cub);
}

void	draw_sprite(t_cub *cub, t_sprite_draw *sd, t_img *tex)
{
	sd->x = sd->start_x;
	while (sd->x < sd->end_x)
	{
		if (sd->depth < cub->z_buffer[sd->x])
		{
			sd->tex_x = (sd->x - sd->left) * tex->width / sd->width;
			sd->y = sd->start_y;
			while (sd->y < sd->end_y)
			{
				sd->tex_y = (sd->y - sd->top) * tex->height / sd->height;
				put_sprite_pixel(cub, tex, sd);
				sd->y++;
			}
		}
		sd->x++;
	}
}

static void	put_sprite_pixel(t_cub *cub, t_img *tex, t_sprite_draw *sd)
{
	char	*dst;
	int		color;

	if (sd->tex_y < 0 || sd->tex_y >= tex->height
		|| sd->tex_x < 0 || sd->tex_x >= tex->width)
		return ;
	dst = tex->addr + (sd->tex_y * tex->line_len
			+ sd->tex_x * (tex->bpp / 8));
	color = *(unsigned int *)dst;
	if ((color & 0x00FFFFFF) != 0)
		my_mlx_pixel_put(&cub->screen, sd->x, sd->y, color);
}
