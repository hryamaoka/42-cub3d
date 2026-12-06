/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/19 21:35:46 by hyamaoka          #+#    #+#             */
/*   Updated: 2026/01/19 21:35:46 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAYCAST_H
# define RAYCAST_H

# include "cub3d.h"

# define SIDE_X 0
# define SIDE_Y 1

void	perform_dda(t_game *game);
void	select_texture(t_game *game, t_img **tex);
void	init_ray_step_x(t_game *game);
void	init_ray_step_y(t_game *game);

#endif
