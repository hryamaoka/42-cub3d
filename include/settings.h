/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   settings.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 11:17:57 by hyamaoka          #+#    #+#             */
/*   Updated: 2026/01/26 12:08:52 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SETTINGS_H
# define SETTINGS_H

# define NUM_IDENTIFIERS 6

# define TEX_NO 0
# define TEX_SO 1
# define TEX_WE 2
# define TEX_EA 3
# define TEX_DOOR -1
# define TEX_SPRITE1 -2
# define TEX_SPRITE2 -3

# define TEX_PATH_DOOR "./assets/textures/door.xpm"
# define TEX_PATH_SPRITE1 "./assets/textures/sprite1.xpm"
# define TEX_PATH_SPRITE2 "./assets/textures/sprite2.xpm"

# define WINDOW_WIDTH 1024
# define WINDOW_HEIGHT 768

# define MOVE_SPEED 0.1
# define PLANE_LENGTH 0.66
# define ROT_SPEED 0.05
# define MOUSE_SENSITIVITY 0.002
# define COLLISION_BUFFER 0.2

# define MM_SCALE 12
# define MM_COLOR_WALL 0xFFFFFF
# define MM_COLOR_PLAYER 0xFF0000
# define MM_COLOR_FLOOR 0x000000
# define MM_OFFSET_X 10
# define MM_OFFSET_Y 10

#endif
