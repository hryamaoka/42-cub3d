/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hyamaoka <hyamaoka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/19 21:30:16 by hyamaoka          #+#    #+#             */
/*   Updated: 2025/04/23 20:30:21 by hyamaoka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	ft_getc(int fd)
{
	static unsigned char	buf[BUFFER_SIZE];
	static unsigned char	*bufp = buf;
	static int				n;

	if (n == 0)
	{
		n = read(fd, buf, BUFFER_SIZE);
		if (n < 0)
			return (READ_ERROR);
		if (n == 0)
			return (EOF);
		bufp = buf;
	}
	if (--n >= 0)
		return (*bufp++);
	return (EOF);
}

static char	*resize_buffer(char *buf, size_t old_size, size_t new_size)
{
	char	*new_buf;

	new_buf = (char *)malloc(new_size);
	if (!new_buf)
	{
		free(buf);
		return (NULL);
	}
	copy_memory(new_buf, buf, old_size);
	free(buf);
	return (new_buf);
}

static char	*read_line_loop(int fd, char *buffer, size_t *i, size_t *buf_size)
{
	int	c;

	c = ft_getc(fd);
	while (c != READ_ERROR && c != EOF)
	{
		if (*i + 1 >= *buf_size)
		{
			buffer = resize_buffer(buffer, *buf_size, *buf_size * 2);
			if (!buffer)
				return (NULL);
			*buf_size *= 2;
		}
		buffer[*i] = (char)c;
		(*i)++;
		if (c == '\n')
			break ;
		c = ft_getc(fd);
	}
	if (*i == 0)
	{
		free(buffer);
		return (NULL);
	}
	buffer[*i] = '\0';
	return (buffer);
}

static char	*read_line(int fd)
{
	char	*buffer;
	size_t	i;
	size_t	buf_size;

	i = 0;
	buf_size = BUFFER_SIZE;
	buffer = (char *)malloc(buf_size);
	if (!buffer)
		return (NULL);
	return (read_line_loop(fd, buffer, &i, &buf_size));
}

char	*get_next_line(int fd)
{
	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0)
		return (NULL);
	return (read_line(fd));
}
