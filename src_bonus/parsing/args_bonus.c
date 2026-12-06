/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   args_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 14:21:13 by jose-cad          #+#    #+#             */
/*   Updated: 2026/02/12 14:21:26 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	check_args(int argc, char **argv)
{
	size_t	len;
	char	*name;

	if (argc != 2)
	{
		ft_putstr_fd(ERR_ARGS, 2);
		return (1);
	}
	name = ft_strrchr(argv[1], '/');
	if (name)
		name++;
	else
		name = argv[1];
	len = ft_strlen(name);
	if (len < 5)
	{
		ft_putstr_fd(ERR_EXT, 2);
		return (1);
	}
	if (ft_strcmp(name + len - 4, ".cub") != 0)
	{
		ft_putstr_fd(ERR_EXT, 2);
		return (1);
	}
	return (0);
}
