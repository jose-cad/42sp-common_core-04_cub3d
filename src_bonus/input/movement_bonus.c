/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 14:12:48 by jose-cad          #+#    #+#             */
/*   Updated: 2026/02/12 14:13:08 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

void	move_player(t_cub *cub, double dx, double dy)
{
	if (!check_collision(cub, cub->player.pos_x + dx, cub->player.pos_y))
		cub->player.pos_x += dx;
	if (!check_collision(cub, cub->player.pos_x, cub->player.pos_y + dy))
		cub->player.pos_y += dy;
	check_exit(cub);
}
