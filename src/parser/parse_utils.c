/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 14:24:52 by hyamaoka          #+#    #+#             */
/*   Updated: 2026/01/26 13:05:04 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"

void	free_textures(t_game *game)
{
	if (game->tex_paths.no)
	{
		free(game->tex_paths.no);
		game->tex_paths.no = NULL;
	}
	if (game->tex_paths.so)
	{
		free(game->tex_paths.so);
		game->tex_paths.so = NULL;
	}
	if (game->tex_paths.we)
	{
		free(game->tex_paths.we);
		game->tex_paths.we = NULL;
	}
	if (game->tex_paths.ea)
	{
		free(game->tex_paths.ea);
		game->tex_paths.ea = NULL;
	}
}

int	is_empty_line(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (line[i] != ' ' && line[i] != '\t' && line[i] != '\n'
			&& line[i] != '\r')
			return (0);
		i++;
	}
	return (1);
}

void	skip_spaces(char **line)
{
	while (**line && (**line == ' ' || **line == '\t' || **line == '\n'
			|| **line == '\r'))
		(*line)++;
}
