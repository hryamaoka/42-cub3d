/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_identifiers.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:01:46 by hyamaoka          #+#    #+#             */
/*   Updated: 2026/01/26 13:33:48 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"

static int	try_parse_identifier(char *line, t_game *game, int *count)
{
	int	i;

	if (is_empty_line(line))
	{
		free(line);
		return (LOOP_CONTINUE);
	}
	i = 0;
	while (line[i] && (line[i] == ' ' || line[i] == '\t'))
		i++;
	if (line[i] == '#' || (line[i] == '/' && line[i + 1] == '/'))
	{
		free(line);
		return (LOOP_CONTINUE);
	}
	if (parse_texture(line, game))
		(*count)++;
	else if (parse_color(line, game))
		(*count)++;
	else
		return (LOOP_STOP);
	free(line);
	return (LOOP_CONTINUE);
}

char	*parse_identifiers(int fd, t_game *game)
{
	char	*line;
	int		parsed_count;

	parsed_count = 0;
	line = get_next_line(fd);
	while (line)
	{
		if (try_parse_identifier(line, game, &parsed_count) == LOOP_CONTINUE)
		{
			line = get_next_line(fd);
			continue ;
		}
		if (parsed_count < NUM_IDENTIFIERS)
		{
			free(line);
			perror_and_exit("Unknown identifier", game);
		}
		return (line);
	}
	if (parsed_count < NUM_IDENTIFIERS)
		perror_and_exit("Missing identifiers", game);
	return (NULL);
}
