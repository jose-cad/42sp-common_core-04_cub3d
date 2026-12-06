/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 14:01:34 by jose-cad          #+#    #+#             */
/*   Updated: 2026/02/12 14:01:50 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	is_wall(t_cub *cub, double x, double y)
{
	return (cub->map.grid[(int)y][(int)x] == '1');
}

static int	hits_wall(t_cub *cub, double x, double y)
{
	if (is_wall(cub, x + COLLISION_DIST, y + COLLISION_DIST))
		return (1);
	if (is_wall(cub, x - COLLISION_DIST, y + COLLISION_DIST))
		return (1);
	if (is_wall(cub, x + COLLISION_DIST, y - COLLISION_DIST))
		return (1);
	if (is_wall(cub, x - COLLISION_DIST, y - COLLISION_DIST))
		return (1);
	return (0);
}

void	move_player(t_cub *cub, double dx, double dy)
{
	if (!hits_wall(cub, cub->player.pos_x + dx, cub->player.pos_y))
		cub->player.pos_x += dx;
	if (!hits_wall(cub, cub->player.pos_x, cub->player.pos_y + dy))
		cub->player.pos_y += dy;
}
