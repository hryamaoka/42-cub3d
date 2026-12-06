/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 14:25:10 by hyamaoka          #+#    #+#             */
/*   Updated: 2026/01/22 15:00:20 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

static void	draw_rect(t_game *game, t_rect_params params)
{
	int	i;
	int	j;

	i = -1;
	while (++i < params.size)
	{
		j = -1;
		while (++j < params.size)
		{
			set_color(game, params.x + j, params.y + i, params.color);
		}
	}
}

static void	draw_player_icon(t_game *game)
{
	int				player_size;
	int				px;
	int				py;
	t_rect_params	params;

	player_size = MM_SCALE / 2;
	px = MM_OFFSET_X + (int)(game->player.x * MM_SCALE) - player_size / 2;
	py = MM_OFFSET_Y + (int)(game->player.y * MM_SCALE) - player_size / 2;
	params.x = px;
	params.y = py;
	params.size = player_size;
	params.color = MM_COLOR_PLAYER;
	draw_rect(game, params);
}

static void	draw_grid_cell(t_game *game, int x, int y)
{
	int				draw_x;
	int				draw_y;
	t_rect_params	params;

	draw_x = MM_OFFSET_X + x * MM_SCALE;
	draw_y = MM_OFFSET_Y + y * MM_SCALE;
	params.x = draw_x;
	params.y = draw_y;
	params.size = MM_SCALE;
	if (x < (int)ft_strlen(game->map.grid[y]))
	{
		if (game->map.grid[y][x] == '1')
		{
			params.color = MM_COLOR_WALL;
			draw_rect(game, params);
		}
		else if (game->map.grid[y][x] != ' ')
		{
			params.color = MM_COLOR_FLOOR;
			draw_rect(game, params);
		}
	}
}

void	draw_minimap(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			if (game->map.grid[y])
				draw_grid_cell(game, x, y);
			x++;
		}
		y++;
	}
	draw_player_icon(game);
}
