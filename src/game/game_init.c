/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/19 22:33:40 by hyamaoka          #+#    #+#             */
/*   Updated: 2026/01/19 22:33:40 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_game(t_game *game)
{
	ft_bzero(game, sizeof(t_game));
	game->floor.r = UNSET;
	game->floor.g = UNSET;
	game->floor.b = UNSET;
	game->ceiling.r = UNSET;
	game->ceiling.g = UNSET;
	game->ceiling.b = UNSET;
	game->map.width = UNSET;
	game->map.height = UNSET;
	game->player.x = UNSET;
	game->player.y = UNSET;
	game->player.dir_x = UNSET;
	game->player.dir_y = UNSET;
	game->player.plane_x = UNSET;
	game->player.plane_y = UNSET;
}
