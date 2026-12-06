/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/20 23:30:48 by hyamaoka          #+#    #+#             */
/*   Updated: 2025/03/15 04:19:32 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static char	**ft_free(char **split_s, size_t j)
{
	size_t	i;

	i = 0;
	while (i < j)
	{
		free(split_s[i]);
		split_s[i] = NULL;
		i++;
	}
	free(split_s);
	split_s = NULL;
	return (NULL);
}

static int	charset_jud(char const s, char c)
{
	if (s == c)
		return (0);
	return (1);
}

static char	*ft_add_s(char const *s, char c)
{
	int		i;
	char	*return_str;

	i = 0;
	while (s[i] != '\0' && charset_jud(s[i], c) == 1)
		i++;
	return_str = (char *)ft_calloc(sizeof(char) * (i + 1), sizeof(char));
	if (return_str == NULL)
		return (NULL);
	i = 0;
	while (s[i] != '\0' && charset_jud(s[i], c) == 1)
	{
		return_str[i] = s[i];
		i++;
	}
	return_str[i] = '\0';
	return (return_str);
}

static char	**ft_array_malloc(char const *s, char c)
{
	size_t	i;
	size_t	array_size;
	char	**return_str;

	if (s == NULL)
		return (NULL);
	i = 0;
	array_size = 0;
	while (s[i] != '\0')
	{
		while (s[i] != '\0' && charset_jud(s[i], c) == 0)
			i++;
		if (s[i] != '\0')
			array_size++;
		while (s[i] != '\0' && charset_jud(s[i], c) == 1)
			i++;
	}
	return_str = (char **)ft_calloc(sizeof(char *) * (array_size + 1), 1);
	return (return_str);
}

char	**ft_split(char const *s, char c)
{
	char	**split_s;
	size_t	i;
	size_t	j;

	split_s = ft_array_malloc(s, c);
	if (split_s == NULL)
		return (NULL);
	i = 0;
	j = 0;
	while (s[i] != '\0')
	{
		while (s[i] != '\0' && charset_jud(s[i], c) == 0)
			i++;
		if (s[i] != '\0')
		{
			split_s[j] = ft_add_s(&s[i], c);
			if (split_s[j] == NULL)
				return (ft_free(split_s, j));
			++j;
		}
		while (s[i] != '\0' && charset_jud(s[i], c) == 1)
			i++;
	}
	split_s[j] = NULL;
	return (split_s);
}
