/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 14:24:55 by hyamaoka          #+#    #+#             */
/*   Updated: 2026/01/20 19:12:56 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSE_H
# define PARSE_H

# include "cub3d.h"

# define PARSE_SUCCESS 1
# define PARSE_ERROR 0
# define PARSE_VALUE_ERROR -1

# define LOOP_CONTINUE 1
# define LOOP_STOP 0

# define MAP_ENDED 1

typedef struct s_map_loader
{
	char	***temp_map;
	int		*height;
	int		*max_width;
}			t_map_loader;

char		*parse_identifiers(int fd, t_game *game);
int			parse_map(int fd, t_game *game, char *first_line);

int			is_empty_line(char *line);
void		skip_spaces(char **line);

int			parse_texture(char *line, t_game *game);
int			parse_color(char *line, t_game *game);
int			parse_rgb_values(char *line, t_color *target);

int			find_player(t_game *game);

int			check_map_chars(t_game *game);
int			check_map_closed(t_game *game);

char		**change_line_to_map(char **map, char *line, int height);
void		cleanup_line(char *line);

int			normalize_map(t_game *game, char **temp_map, int height,
				int max_width);
void		validate_map_content(t_game *game);

#endif
