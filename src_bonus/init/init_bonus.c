/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 14:12:39 by jose-cad          #+#    #+#             */
/*   Updated: 2026/02/12 14:13:22 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	init_keys(t_cub *cub);
static void	init_textures_and_sprites(t_cub *cub);

void	init_cub(t_cub *cub)
{
	cub->mlx = NULL;
	cub->win = NULL;
	cub->screen.img = NULL;
	cub->screen.addr = NULL;
	cub->z_buffer = NULL;
	cub->last_frame = 0;
	cub->map.minimap.enabled = 1;
	cub->map.minimap.scale = MINIMAP_SCALE;
	init_map(&cub->map);
	init_textures_and_sprites(cub);
	init_keys(cub);
}

void	init_map(t_map *map)
{
	map->no_texture = NULL;
	map->so_texture = NULL;
	map->we_texture = NULL;
	map->ea_texture = NULL;
	map->floor_color = -1;
	map->ceil_color = -1;
	map->grid = NULL;
	map->player_dir = 0;
	map->width = 0;
	map->height = 0;
	map->doors = NULL;
	map->num_doors = 0;
	map->sprites = NULL;
	map->num_sprites = 0;
	map->has_exit = 0;
}

static void	init_textures_and_sprites(t_cub *cub)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		cub->map.textures[i].img = NULL;
		i++;
	}
	i = 0;
	while (i < 9)
	{
		cub->map.sprite_frames[i].img = NULL;
		i++;
	}
}

static void	init_keys(t_cub *cub)
{
	cub->keys.w = 0;
	cub->keys.a = 0;
	cub->keys.s = 0;
	cub->keys.d = 0;
	cub->keys.left = 0;
	cub->keys.right = 0;
}
