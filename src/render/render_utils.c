/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/22 14:55:00 by hyamaoka          #+#    #+#             */
/*   Updated: 2026/01/22 15:28:17 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

void	set_color(t_game *game, int x, int y, int color)
{
	char	*dst;
	int		pixel_idx;

	if (x < 0 || x >= game->canvas.width || y < 0 || y >= game->canvas.height)
		return ;
	pixel_idx = (y * game->canvas.line_length) + (x
			* (game->canvas.bits_per_pixel / 8));
	dst = game->canvas.addr + pixel_idx;
	if (game->canvas.endian == 0)
	{
		*(dst + 0) = color & 0xFF;
		*(dst + 1) = (color >> 8) & 0xFF;
		*(dst + 2) = (color >> 16) & 0xFF;
	}
	else
	{
		*(dst + 0) = 0xFF;
		*(dst + 1) = (color >> 16) & 0xFF;
		*(dst + 2) = (color >> 8) & 0xFF;
		*(dst + 3) = color & 0xFF;
	}
}
