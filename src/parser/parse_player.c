/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_player.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 14:24:42 by hyamaoka          #+#    #+#             */
/*   Updated: 2026/01/26 15:27:59 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"

static void	set_ns_direction(t_game *game)
{
	if (game->player.direction == 'N')
	{
		game->player.dir_x = 0;
		game->player.dir_y = -1;
		game->player.plane_x = PLANE_LENGTH;
		game->player.plane_y = 0;
	}
	else if (game->player.direction == 'S')
	{
		game->player.dir_x = 0;
		game->player.dir_y = 1;
		game->player.plane_x = -PLANE_LENGTH;
		game->player.plane_y = 0;
	}
}

static void	set_we_direction(t_game *game)
{
	if (game->player.direction == 'E')
	{
		game->player.dir_x = 1;
		game->player.dir_y = 0;
		game->player.plane_x = 0;
		game->player.plane_y = PLANE_LENGTH;
	}
	else if (game->player.direction == 'W')
	{
		game->player.dir_x = -1;
		game->player.dir_y = 0;
		game->player.plane_x = 0;
		game->player.plane_y = -PLANE_LENGTH;
	}
}

void	set_direction(t_game *game)
{
	set_ns_direction(game);
	set_we_direction(game);
}

static void	set_player_info(t_game *game, int x, int y, char dir)
{
	game->player.x = x + 0.5;
	game->player.y = y + 0.5;
	game->player.direction = dir;
	set_direction(game);
}

int	find_player(t_game *game)
{
	int	y;
	int	x;
	int	count;

	count = 0;
	y = 0;
	while (game->map.grid[y])
	{
		x = 0;
		while (game->map.grid[y][x])
		{
			if (ft_strchr("NSWE", game->map.grid[y][x]))
			{
				count++;
				set_player_info(game, x, y, game->map.grid[y][x]);
			}
			x++;
		}
		y++;
	}
	if (count != 1)
		return (0);
	return (1);
}
