/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+
	+:+     */
/*   By: hyamaoka <hyamaoka@student.42tokyo.jp>     +#+  +:+
	+#+        */
/*                                                +#+#+#+#+#+
	+#+           */
/*   Created: 2026/01/16 14:23:56 by hyamaoka          #+#    #+#             */
/*   Updated: 2026/01/17 22:30:00 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "input.h"

void	move_forward(t_game *game)
{
	try_move(game, game->player.dir_x, game->player.dir_y);
}

void	move_backward(t_game *game)
{
	try_move(game, -game->player.dir_x, -game->player.dir_y);
}

void	move_left(t_game *game)
{
	try_move(game, game->player.dir_y, -game->player.dir_x);
}

void	move_right(t_game *game)
{
	try_move(game, -game->player.dir_y, game->player.dir_x);
}
