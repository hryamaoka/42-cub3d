/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 14:50:54 by hyamaoka          #+#    #+#             */
/*   Updated: 2026/01/26 13:23:07 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	close_game(t_game *game)
{
	free_all(game);
	exit(0);
	return (0);
}

static int	init_z_buffer(t_game *game, int w)
{
	game->z_buffer = malloc(sizeof(double) * w);
	if (!game->z_buffer)
		return (0);
	return (1);
}

static int	init_canvas(t_game *game, int w, int h)
{
	game->canvas.mlx_img = mlx_new_image(game->mlx, w, h);
	if (!game->canvas.mlx_img)
		return (0);
	game->canvas.addr = mlx_get_data_addr(game->canvas.mlx_img,
			&game->canvas.bits_per_pixel, &game->canvas.line_length,
			&game->canvas.endian);
	if (!game->canvas.addr)
		return (0);
	game->canvas.width = w;
	game->canvas.height = h;
	return (1);
}

int	init_window(t_game *game)
{
	int	w;
	int	h;

	game->mlx = mlx_init();
	if (!game->mlx)
		return (0);
	w = WINDOW_WIDTH;
	h = WINDOW_HEIGHT;
	game->win = mlx_new_window(game->mlx, w, h, "cub3D");
	if (!game->win)
		return (0);
	if (!init_canvas(game, w, h))
		return (0);
	if (!init_z_buffer(game, w))
		return (0);
	mlx_hook(game->win, 2, 1L << 0, key_press, game);
	mlx_hook(game->win, 6, 1L << 6, mouse_handler, game);
	mlx_hook(game->win, 17, 0, close_game, game);
	mlx_loop_hook(game->mlx, render_frame, game);
	return (1);
}
