/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 13:33:23 by hyamaoka          #+#    #+#             */
/*   Updated: 2026/01/26 13:18:59 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"

static int	update_map_data(char *line, t_map_loader *loader)
{
	int		current_width;
	char	**new_map;

	current_width = ft_strlen(line);
	if (*loader->max_width < current_width)
		*loader->max_width = current_width;
	new_map = change_line_to_map(*loader->temp_map, line, *loader->height);
	if (!new_map)
		return (0);
	*loader->temp_map = new_map;
	(*loader->height)++;
	return (1);
}

static int	process_map_line(char *line, t_map_loader *loader, int *map_ended)
{
	if (is_empty_line(line))
	{
		if (*loader->height > 0)
			*map_ended = MAP_ENDED;
		return (free(line), 1);
	}
	if (*map_ended == MAP_ENDED)
	{
		free(line);
		return (0);
	}
	cleanup_line(line);
	if (!update_map_data(line, loader))
	{
		free(line);
		return (0);
	}
	return (1);
}

static int	read_lines(int fd, t_map_loader *loader, char *first_line)
{
	char	*line;
	int		map_ended;

	map_ended = 0;
	line = first_line;
	while (line)
	{
		if (!process_map_line(line, loader, &map_ended))
		{
			if (*loader->temp_map)
				free_split(*loader->temp_map);
			return (0);
		}
		line = get_next_line(fd);
	}
	return (1);
}

static void	init_loader(t_map_loader *loader, char ***temp_map, int *height,
		int *max_width)
{
	*height = 0;
	*max_width = 0;
	*temp_map = NULL;
	loader->temp_map = temp_map;
	loader->height = height;
	loader->max_width = max_width;
}

int	parse_map(int fd, t_game *game, char *first_line)
{
	char			**temp_map;
	int				height;
	int				max_width;
	t_map_loader	loader;

	init_loader(&loader, &temp_map, &height, &max_width);
	if (!read_lines(fd, &loader, first_line))
		return (0);
	if (height == 0)
	{
		if (temp_map)
			free_split(temp_map);
		return (0);
	}
	if (!normalize_map(game, temp_map, height, max_width))
	{
		if (temp_map)
			free_split(temp_map);
		return (0);
	}
	validate_map_content(game);
	return (1);
}
