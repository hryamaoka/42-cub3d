/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures_init.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 14:25:00 by hyamaoka          #+#    #+#             */
/*   Updated: 2026/01/26 13:41:57 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

int	load_texture(t_game *game, int idx, char *path)
{
	t_img	*target_tex;

	if (!path)
		return (0);
	if (idx == TEX_DOOR)
		target_tex = &game->door_tex;
	else if (idx == TEX_SPRITE1)
		target_tex = &game->sprite_tex[0];
	else if (idx == TEX_SPRITE2)
		target_tex = &game->sprite_tex[1];
	else
		target_tex = &game->wall_tex[idx];
	target_tex->mlx_img = mlx_xpm_file_to_image(game->mlx, path,
			&target_tex->width, &target_tex->height);
	if (!target_tex->mlx_img)
		return (0);
	target_tex->addr = mlx_get_data_addr(target_tex->mlx_img,
			&target_tex->bits_per_pixel, &target_tex->line_length,
			&target_tex->endian);
	if (!target_tex->addr)
		return (0);
	return (1);
}

int	init_textures(t_game *game)
{
	if (!load_texture(game, TEX_NO, game->tex_paths.no))
		return (0);
	if (!load_texture(game, TEX_SO, game->tex_paths.so))
		return (0);
	if (!load_texture(game, TEX_WE, game->tex_paths.we))
		return (0);
	if (!load_texture(game, TEX_EA, game->tex_paths.ea))
		return (0);
	if (!load_texture(game, TEX_DOOR, TEX_PATH_DOOR))
		return (0);
	if (!load_texture(game, TEX_SPRITE1, TEX_PATH_SPRITE1))
		return (0);
	if (!load_texture(game, TEX_SPRITE2, TEX_PATH_SPRITE2))
		return (0);
	return (1);
}

unsigned int	get_texture_color(t_img *tex, int x, int y)
{
	char	*dst;

	if (x < 0)
		x = 0;
	if (x >= tex->width)
		x = tex->width - 1;
	if (y < 0)
		y = 0;
	if (y >= tex->height)
		y = tex->height - 1;
	dst = tex->addr + (y * tex->line_length + x * (tex->bits_per_pixel / 8));
	return (*(unsigned int *)dst);
}
