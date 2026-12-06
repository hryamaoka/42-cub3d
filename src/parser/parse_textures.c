/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_textures.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:02:13 by hyamaoka          #+#    #+#             */
/*   Updated: 2026/01/26 14:05:24 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"

static int	set_texture(char **texture, char *path)
{
	char	*trimmed_path;
	size_t	len;

	if (*texture)
		return (PARSE_ERROR);
	trimmed_path = ft_strtrim(path, " \t\n\r");
	if (!trimmed_path)
		return (PARSE_ERROR);
	len = ft_strlen(trimmed_path);
	if (len < 4 || ft_strncmp(trimmed_path + len - 4, ".xpm", 5))
	{
		free(trimmed_path);
		return (PARSE_ERROR);
	}
	*texture = trimmed_path;
	return (PARSE_SUCCESS);
}

static char	**get_texture_target(char *id, t_game *game)
{
	if (!ft_strncmp("NO", id, 3))
		return (&game->tex_paths.no);
	if (!ft_strncmp("SO", id, 3))
		return (&game->tex_paths.so);
	if (!ft_strncmp("WE", id, 3))
		return (&game->tex_paths.we);
	if (!ft_strncmp("EA", id, 3))
		return (&game->tex_paths.ea);
	return (NULL);
}

int	parse_texture(char *line, t_game *game)
{
	char	**split;
	char	**target;

	split = ft_split(line, ' ');
	if (!split || !split[0])
		return (free_split(split), PARSE_ERROR);
	target = get_texture_target(split[0], game);
	if (!target)
		return (free_split(split), PARSE_ERROR);
	if (!split[1])
	{
		free_split(split);
		free(line);
		perror_and_exit("Missing texture path", game);
	}
	if (set_texture(target, split[1]) == PARSE_ERROR)
	{
		free_split(split);
		free(line);
		perror_and_exit("Invalid texture", game);
	}
	free_split(split);
	return (PARSE_SUCCESS);
}
