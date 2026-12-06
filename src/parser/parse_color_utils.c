/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_color_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/18 01:05:00 by hyamaoka          #+#    #+#             */
/*   Updated: 2026/01/19 19:35:40 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"

static int	parse_int_value(char **line)
{
	int	num;

	skip_spaces(line);
	if (!**line || !ft_isdigit(**line))
		return (PARSE_VALUE_ERROR);
	num = 0;
	while (ft_isdigit(**line))
	{
		if (num > 255)
			return (PARSE_VALUE_ERROR);
		num = num * 10 + (**line - '0');
		(*line)++;
	}
	if (num > 255)
		return (PARSE_VALUE_ERROR);
	return (num);
}

static int	parse_next_component(char **line, int *val, int is_last)
{
	*val = parse_int_value(line);
	if (*val == PARSE_VALUE_ERROR)
		return (PARSE_ERROR);
	skip_spaces(line);
	if (is_last)
	{
		if (**line != '\0')
			return (PARSE_ERROR);
	}
	else
	{
		if (**line != ',')
			return (PARSE_ERROR);
		(*line)++;
	}
	return (PARSE_SUCCESS);
}

int	parse_rgb_values(char *line, t_color *target)
{
	if (target->r != UNSET || target->g != UNSET || target->b != UNSET)
		return (PARSE_ERROR);
	if (!parse_next_component(&line, &target->r, 0)
		|| !parse_next_component(&line, &target->g, 0)
		|| !parse_next_component(&line, &target->b, 1))
		return (PARSE_ERROR);
	return (PARSE_SUCCESS);
}
