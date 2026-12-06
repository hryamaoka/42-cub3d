/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_main.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 14:24:24 by hyamaoka          #+#    #+#             */
/*   Updated: 2026/01/26 12:49:31 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"

void	parse(char *filename, t_game *game)
{
	int		fd;
	char	*first_line;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
	{
		perror_and_exit("Could not open file", game);
	}
	first_line = parse_identifiers(fd, game);
	if (!parse_map(fd, game, first_line))
	{
		close(fd);
		perror_and_exit("Invalid map", game);
	}
	close(fd);
}
