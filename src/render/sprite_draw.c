/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_draw.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/19 23:45:00 by hyamaoka          #+#    #+#             */
/*   Updated: 2026/01/26 13:23:05 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

static void	draw_sprite_pixel(t_game *game, int x, int y, int color)
{
	if ((color & 0x00FFFFFF) != 0)
	{
		set_color(game, x, y, color);
	}
}

static void	draw_stripe_pixels(t_game *game, t_sprite_vars *vars, int screen_x)
{
	int				y;
	int				d;
	int				tex_y;
	int				tex_x;
	unsigned int	color;

	tex_x = (int)(256 * (screen_x - (-vars->sprite_width / 2
					+ vars->sprite_center_x)) * vars->tex->width
			/ vars->sprite_width) / 256;
	y = vars->draw_start_y;
	while (y < vars->draw_end_y)
	{
		d = y * 256 - game->canvas.height * 128 + vars->sprite_height * 128;
		tex_y = ((d * vars->tex->height) / vars->sprite_height) / 256;
		color = get_texture_color(vars->tex, tex_x, tex_y);
		draw_sprite_pixel(game, screen_x, y, color);
		y++;
	}
}

void	draw_stripe(t_game *game, t_sprite_vars *vars, int screen_x)
{
	if (vars->transform_y > 0 && screen_x > 0 && screen_x < game->canvas.width
		&& vars->transform_y < game->z_buffer[screen_x]
		&& vars->sprite_width > 0 && vars->sprite_height > 0)
	{
		draw_stripe_pixels(game, vars, screen_x);
	}
}
