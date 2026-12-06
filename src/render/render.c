/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/22 14:56:54 by hyamaoka          #+#    #+#             */
/*   Updated: 2026/01/22 15:00:19 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

void	draw_floor_ceiling(t_game *game, int x, int draw_start, int draw_end)
{
	int	y;

	y = 0;
	while (y < draw_start)
	{
		set_color(game, x, y,
			(game->ceiling.r << 16) | (game->ceiling.g << 8) | game->ceiling.b);
		y++;
	}
	y = draw_end;
	while (y < game->canvas.height)
	{
		set_color(game, x, y,
			(game->floor.r << 16) | (game->floor.g << 8) | game->floor.b);
		y++;
	}
}

static void	draw_wall_pixel(t_game *game, t_draw_tex_line *p, int y, int tex_y)
{
	int	color;

	color = get_texture_color(p->tex, p->tex_x, tex_y);
	set_color(game, p->x, y, color);
}

void	draw_textured_line(t_game *game, t_draw_tex_line params)
{
	int		y;
	int		tex_y;
	double	step;
	double	tex_pos;

	step = 1.0 * params.tex->height / game->ray.wall_height;
	tex_pos = (params.draw[0] - game->canvas.height / 2 + game->ray.wall_height
			/ 2) * step;
	y = params.draw[0];
	while (y < params.draw[1])
	{
		tex_y = (int)tex_pos & (params.tex->height - 1);
		tex_pos += step;
		draw_wall_pixel(game, &params, y, tex_y);
		y++;
	}
}

int	render_frame(t_game *game)
{
	raycast(game);
	draw_sprites(game);
	draw_minimap(game);
	mlx_put_image_to_window(game->mlx, game->win, game->canvas.mlx_img, 0, 0);
	game->frame_count++;
	return (0);
}
