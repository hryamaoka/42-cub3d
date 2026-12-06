/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:17:01 by hyamaoka          #+#    #+#             */
/*   Updated: 2026/01/26 13:14:36 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

void	calc_sprite_distances(t_game *game, int *order, double *dist)
{
	int	i;

	i = -1;
	while (++i < game->num_sprites)
	{
		order[i] = i;
		dist[i] = ((game->player.x - game->sprites[i].x) * (game->player.x
					- game->sprites[i].x) + (game->player.y
					- game->sprites[i].y) * (game->player.y
					- game->sprites[i].y));
	}
}

void	sort_sprites(int *order, double *dist, int amount)
{
	int		i;
	int		j;
	double	tmp_dist;
	int		tmp_order;

	i = 0;
	while (i < amount - 1)
	{
		j = 0;
		while (j < amount - i - 1)
		{
			if (dist[j] < dist[j + 1])
			{
				tmp_dist = dist[j];
				dist[j] = dist[j + 1];
				dist[j + 1] = tmp_dist;
				tmp_order = order[j];
				order[j] = order[j + 1];
				order[j + 1] = tmp_order;
			}
			j++;
		}
		i++;
	}
}

static void	calc_sprite_transform(t_game *game, t_sprite *sprite,
		t_sprite_vars *vars)
{
	double	relative_x;
	double	relative_y;
	double	inv_det;
	double	transform_x;

	relative_x = sprite->x - game->player.x;
	relative_y = sprite->y - game->player.y;
	inv_det = 1.0 / (game->player.plane_x * game->player.dir_y
			- game->player.dir_x * game->player.plane_y);
	transform_x = inv_det * (game->player.dir_y * relative_x
			- game->player.dir_x * relative_y);
	vars->transform_y = inv_det * (-game->player.plane_y * relative_x
			+ game->player.plane_x * relative_y);
	if (fabs(vars->transform_y) < 1e-5)
		vars->transform_y = 1e-5;
	vars->sprite_center_x = (int)((game->canvas.width / 2) * (1 + transform_x
				/ vars->transform_y));
}

static void	calc_sprite_dims(t_game *game, t_sprite_vars *vars)
{
	vars->sprite_height = ft_abs((int)(game->canvas.height
				/ (vars->transform_y)));
	vars->draw_start_y = -vars->sprite_height / 2 + game->canvas.height / 2;
	if (vars->draw_start_y < 0)
		vars->draw_start_y = 0;
	vars->draw_end_y = vars->sprite_height / 2 + game->canvas.height / 2;
	if (vars->draw_end_y >= game->canvas.height)
		vars->draw_end_y = game->canvas.height - 1;
	vars->sprite_width = ft_abs((int)(game->canvas.height
				/ (vars->transform_y)));
	vars->draw_start_x = -vars->sprite_width / 2 + vars->sprite_center_x;
	if (vars->draw_start_x < 0)
		vars->draw_start_x = 0;
	vars->draw_end_x = vars->sprite_width / 2 + vars->sprite_center_x;
	if (vars->draw_end_x >= game->canvas.width)
		vars->draw_end_x = game->canvas.width - 1;
}

void	setup_sprite_vars(t_game *game, t_sprite *sprite, t_sprite_vars *vars)
{
	calc_sprite_transform(game, sprite, vars);
	calc_sprite_dims(game, vars);
	vars->tex = &game->sprite_tex[(game->frame_count / 10) % 2];
}
