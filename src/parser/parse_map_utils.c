/* ************************************************************************** */
/*																			  */
/*														  :::	   ::::::::	  */
/*	 parse_map_utils.c									:+:		 :+:	:+:	  */
/*													  +:+ +:+		  +:+	  */
/*	 By: hyamaoka <hyamaoka@student.42tokyo.jp>		+#+	 +:+	   +#+		  */
/*												  +#+#+#+#+#+	+#+			  */
/*	 Created: 2026/01/16 14:24:29 by hyamaoka		   #+#	  #+#			  */
/*	 Updated: 2026/01/16 14:24:29 by hyamaoka		  ###	########.fr		  */
/*																			  */
/* ************************************************************************** */

#include "parse.h"

char	**change_line_to_map(char **map, char *line, int height)
{
	char	**new_map;
	int		i;

	new_map = malloc(sizeof(char *) * (height + 2));
	if (!new_map)
		return (NULL);
	i = 0;
	while (i < height)
	{
		new_map[i] = map[i];
		i++;
	}
	new_map[height] = line;
	new_map[height + 1] = NULL;
	if (map)
		free(map);
	return (new_map);
}

void	cleanup_line(char *line)
{
	char	*newline;

	newline = ft_strchr(line, '\n');
	if (newline)
		*newline = '\0';
	newline = ft_strchr(line, '\r');
	if (newline)
		*newline = '\0';
}

int	normalize_map(t_game *game, char **temp_map, int height, int max_width)
{
	int		i;
	char	*new_row;

	i = 0;
	while (i < height)
	{
		new_row = malloc(max_width + 1);
		if (!new_row)
			return (0);
		ft_memset(new_row, ' ', max_width);
		new_row[max_width] = '\0';
		ft_memcpy(new_row, temp_map[i], ft_strlen(temp_map[i]));
		free(temp_map[i]);
		temp_map[i] = new_row;
		i++;
	}
	game->map.grid = temp_map;
	game->map.height = height;
	game->map.width = max_width;
	return (1);
}

void	validate_map_content(t_game *game)
{
	if (!check_map_chars(game))
		perror_and_exit("Invalid map characters", game);
	if (!check_map_closed(game))
		perror_and_exit("Map is not closed", game);
	if (!find_player(game))
		perror_and_exit("Invalid player", game);
}
