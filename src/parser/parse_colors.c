/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_colors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:02:00 by hyamaoka          #+#    #+#             */
/*   Updated: 2026/01/26 14:05:38 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"

static t_color	*get_color_target(char *id, t_game *game)
{
	if (!ft_strncmp("F", id, 2))
		return (&game->floor);
	if (!ft_strncmp("C", id, 2))
		return (&game->ceiling);
	return (NULL);
}

int	parse_color(char *line, t_game *game)
{
	char	**split;
	t_color	*target;

	split = ft_split(line, ' ');
	if (!split || !split[0])
		return (free_split(split), PARSE_ERROR);
	target = get_color_target(split[0], game);
	if (!target)
		return (free_split(split), PARSE_ERROR);
	if (!split[1])
	{
		free_split(split);
		free(line);
		perror_and_exit("Missing color values", game);
	}
	if (!parse_rgb_values(split[1], target))
	{
		free_split(split);
		free(line);
		perror_and_exit("Invalid Color", game);
	}
	free_split(split);
	return (PARSE_SUCCESS);
}
