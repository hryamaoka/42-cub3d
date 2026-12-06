/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:16:47 by hyamaoka          #+#    #+#             */
/*   Updated: 2026/01/26 11:16:50 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
# define RENDER_H

# include "cub3d.h"

typedef struct s_sprite_vars
{
	double	transform_y;
	int		sprite_center_x;
	int		sprite_height;
	int		sprite_width;
	int		draw_start_x;
	int		draw_end_x;
	int		draw_start_y;
	int		draw_end_y;
	t_img	*tex;
}			t_sprite_vars;

typedef struct s_rect_params
{
	int		x;
	int		y;
	int		size;
	int		color;
}			t_rect_params;

typedef struct s_draw_tex_line
{
	int		x;
	int		*draw;
	t_img	*tex;
	int		tex_x;
}			t_draw_tex_line;

void		select_texture(t_game *game, t_img **tex);
void		sort_sprites(int *order, double *dist, int amount);
void		calc_sprite_distances(t_game *game, int *order, double *dist);
void		setup_sprite_vars(t_game *game, t_sprite *sprite,
				t_sprite_vars *vars);
void		draw_stripe(t_game *game, t_sprite_vars *vars, int screen_x);
void		set_color(t_game *game, int x, int y, int color);

void		draw_textured_line(t_game *game, t_draw_tex_line params);
void		draw_floor_ceiling(t_game *game, int x, int draw_start,
				int draw_end);
void		draw_minimap(t_game *game);
void		draw_sprites(t_game *game);

#endif
