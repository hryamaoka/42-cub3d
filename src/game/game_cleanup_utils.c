/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_cleanup_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 16:25:00 by hyamaoka          #+#    #+#             */
/*   Updated: 2026/01/26 16:25:09 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	free_split(char **split)
{
	int	i;

	i = 0;
	if (!split)
		return ;
	while (split[i])
		free(split[i++]);
	free(split);
}

void	destroy_img_safe(void *mlx, t_img *img)
{
	if (img && img->mlx_img)
	{
		mlx_destroy_image(mlx, img->mlx_img);
		img->mlx_img = NULL;
	}
}
