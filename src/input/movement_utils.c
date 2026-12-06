/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 22:30:00 by hyamaoka          #+#    #+#             */
/*   Updated: 2026/01/19 19:34:44 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "input.h"

static int	is_walkable(t_game *game, double x, double y)
{
	char	c;

	if (x < 0 || x >= game->map.width || y < 0 || y >= game->map.height)
		return (0);
	c = game->map.grid[(int)y][(int)x];
	return (c != '1' && c != 'D');
}

void	try_move(t_game *game, double dx, double dy)
{
	double	new_x;
	double	new_y;
	double	check_x;
	double	check_y;

	new_x = game->player.x + dx * MOVE_SPEED;
	new_y = game->player.y + dy * MOVE_SPEED;
	if (dx > 0)
		check_x = new_x + COLLISION_BUFFER;
	else
		check_x = new_x - COLLISION_BUFFER;
	if (dy > 0)
		check_y = new_y + COLLISION_BUFFER;
	else
		check_y = new_y - COLLISION_BUFFER;
	if (is_walkable(game, check_x, game->player.y))
		game->player.x = new_x;
	if (is_walkable(game, game->player.x, check_y))
		game->player.y = new_y;
}
