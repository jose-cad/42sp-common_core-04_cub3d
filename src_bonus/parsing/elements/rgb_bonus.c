/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rgb_bonus.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-cad <jose-cad@student.42sp.org.b      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 14:14:09 by jose-cad          #+#    #+#             */
/*   Updated: 2026/02/12 14:15:25 by jose-cad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static int	validate_split(char **split, char *line);
static char	*rgb_value_error(char *str);
static void	free_split_array(char **split);
static int	get_rgb_values(char **split, int *r, int *g, int *b);

int	parse_rgb(char *line)
{
	int		r;
	int		g;
	int		b;
	char	**split;

	split = ft_split(line, ',');
	if (!split)
		return (ft_putstr_fd(ERR_MALLOC, 2), -1);
	if (!validate_split(split, line))
		return (-1);
	return (get_rgb_values(split, &r, &g, &b));
}

static char	*rgb_value_error(char *str)
{
	int	i;
	int	start;
	int	len;

	i = 0;
	while (str[i] && ft_isspace(str[i]))
		i++;
	if (!ft_isdigit(str[i]))
		return ("Error\nRGB must be numeric\n");
	start = i;
	while (ft_isdigit(str[i]))
		i++;
	len = i - start;
	while (str[i] && ft_isspace(str[i]))
		i++;
	if (str[i])
		return ("Error\nRGB must be numeric\n");
	if (len > 3)
		return ("Error\nRGB value must have at most 3 digits\n");
	if (len == 3 && ft_strncmp(&str[start], "255", 3) > 0)
		return ("Error\nColor range must be 0-255\n");
	return (NULL);
}

static int	get_rgb_values(char **split, int *r, int *g, int *b)
{
	*r = ft_atoi(split[0]);
	*g = ft_atoi(split[1]);
	*b = ft_atoi(split[2]);
	free_split_array(split);
	if (*r < 0 || *r > 255 || *g < 0 || *g > 255 || *b < 0 || *b > 255)
		return (ft_putstr_fd("Error\nColor range must be 0-255\n", 2), -1);
	return ((*r << 16) | (*g << 8) | *b);
}

static void	free_split_array(char **split)
{
	int	i;

	i = -1;
	while (split[++i])
		free(split[i]);
	free(split);
}

static int	validate_split(char **split, char *line)
{
	int		i;
	int		commas;
	char	*err;

	commas = 0;
	i = -1;
	while (line[++i])
	{
		if (line[i] == ',')
			commas++;
	}
	if (commas != 2 || !split[0] || !split[1] || !split[2] || split[3])
	{
		free_split_array(split);
		return (ft_putstr_fd("Error\nInvalid color format\n", 2), 0);
	}
	i = -1;
	while (++i < 3)
	{
		err = rgb_value_error(split[i]);
		if (err)
			return (free_split_array(split), ft_putstr_fd(err, 2), 0);
	}
	return (1);
}
