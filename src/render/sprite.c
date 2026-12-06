/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:01:30 by hyamaoka          #+#    #+#             */
/*   Updated: 2026/01/26 11:01:32 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

static int	count_sprites(t_game *game)
{
	int	y;
	int	x;
	int	count;

	count = 0;
	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			if (game->map.grid[y][x] == '2')
				count++;
			x++;
		}
		y++;
	}
	return (count);
}

static void	fill_sprites(t_game *game)
{
	int	y;
	int	x;
	int	i;

	y = 0;
	i = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			if (game->map.grid[y][x] == '2')
			{
				game->sprites[i].x = x + 0.5;
				game->sprites[i].y = y + 0.5;
				game->map.grid[y][x] = '0';
				i++;
			}
			x++;
		}
		y++;
	}
}

void	init_sprites(t_game *game)
{
	game->num_sprites = count_sprites(game);
	if (game->num_sprites > 0)
	{
		game->sprites = malloc(sizeof(t_sprite) * game->num_sprites);
		if (!game->sprites)
			perror_and_exit("Malloc failed", game);
		fill_sprites(game);
	}
	else
	{
		game->sprites = NULL;
	}
}

static void	render_sprite(t_game *game, int i, int *order)
{
	t_sprite_vars	vars;
	int				screen_x;

	setup_sprite_vars(game, &game->sprites[order[i]], &vars);
	screen_x = vars.draw_start_x;
	while (screen_x < vars.draw_end_x)
	{
		draw_stripe(game, &vars, screen_x);
		screen_x++;
	}
}

void	draw_sprites(t_game *game)
{
	int		i;
	int		*order;
	double	*dist;

	if (game->num_sprites == 0)
		return ;
	order = malloc(sizeof(int) * game->num_sprites);
	dist = malloc(sizeof(double) * game->num_sprites);
	if (!order || !dist)
	{
		free(order);
		free(dist);
		return ;
	}
	calc_sprite_distances(game, order, dist);
	sort_sprites(order, dist, game->num_sprites);
	i = -1;
	while (++i < game->num_sprites)
		render_sprite(game, i, order);
	free(order);
	free(dist);
}
