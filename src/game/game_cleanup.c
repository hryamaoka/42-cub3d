/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_cleanup.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/19 19:50:39 by hyamaoka          #+#    #+#             */
/*   Updated: 2026/01/26 16:23:00 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	free_tex_paths(t_game *game)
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

static void	free_images(t_game *game)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		destroy_img_safe(game->mlx, &game->wall_tex[i]);
		i++;
	}
	destroy_img_safe(game->mlx, &game->door_tex);
	destroy_img_safe(game->mlx, &game->sprite_tex[0]);
	destroy_img_safe(game->mlx, &game->sprite_tex[1]);
	destroy_img_safe(game->mlx, &game->canvas);
}

static void	free_game_data(t_game *game)
{
	free_tex_paths(game);
	if (game->map.grid)
	{
		free_split(game->map.grid);
		game->map.grid = NULL;
	}
	if (game->z_buffer)
	{
		free(game->z_buffer);
		game->z_buffer = NULL;
	}
	if (game->sprites)
	{
		free(game->sprites);
		game->sprites = NULL;
	}
}

static void	free_mlx_resources(t_game *game)
{
	if (game->mlx)
	{
		free_images(game);
		if (game->win)
		{
			mlx_destroy_window(game->mlx, game->win);
			game->win = NULL;
		}
		mlx_destroy_display(game->mlx);
		free(game->mlx);
		game->mlx = NULL;
	}
}

void	free_all(t_game *game)
{
	if (!game)
		return ;
	free_game_data(game);
	free_mlx_resources(game);
}
