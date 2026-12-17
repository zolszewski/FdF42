/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   0_init_parsing.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zoolszew <zoolszew@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/16 13:35:04 by zoolszew          #+#    #+#             */
/*   Updated: 2025/01/16 20:54:14 by zoolszew         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"
#include <errno.h>

void	write_error_message(const char *message, size_t length)
{
	ssize_t	written;
	size_t	offset;

	offset = 0;
	while (offset < length)
	{
		written = write(STDERR_FILENO, message + offset, length - offset);
		if (written > 0)
			offset += (size_t)written;
		else if (written == -1 && errno == EINTR)
			continue ;
		else
			break ;
	}
}

void	init_file(t_file *file)
{
	file->fd = -1;
	file->model_size = 0;
	file->read_bytes = 0;
	file->read_size = 9;
	file->str_size = 10;
	file->offset = 0;
	file->lines = 0;
	file->columns = 0;
	file->str = NULL;
}

char	increasevector(t_file *file)
{
	char	*strtmp;
	int		i;

	(*file).str_size = ((*file).str_size + (*file).read_size) << 1;
	strtmp = malloc((*file).str_size * sizeof(char));
	if (strtmp == NULL)
		return (free((*file).str), 1);
	(*file).read_size <<= 1;
	i = -1;
	while (++i < (*file).str_size)
		*(strtmp + i) = 0;
	i = -1;
	while (++i < (*file).offset)
		*(strtmp + i) = *((*file).str + i);
	free((*file).str);
	(*file).str = strtmp;
	return (0);
}

void	file_parsing(char *path, t_camera *camera, \
		t_screen *screen, t_file *file)
{
	init_file(file);
	if (path == NULL)
		return (write_error_message("NULL path.\n", sizeof("NULL path.\n") - 1), (void)0);
	(*file).fd = open(path, O_RDONLY);
	if ((*file).fd == -1)
		return ((void)0);
	(*file).str = malloc((*file).str_size * sizeof(char));
	if ((*file).str == NULL)
		return (write_error_message("malloc failed.\n", sizeof("malloc failed.\n") - 1), (void)0);
	(*file).read_bytes = read((*file).fd, (*file).str, (*file).read_size);
	(*file).offset += (*file).read_bytes;
	while ((*file).read_bytes > 0)
	{
		if ((*file).offset + (*file).read_size > (*file).str_size)
			if (increasevector(file))
				return (write_error_message("malloc failed.\n", sizeof("malloc failed.\n") - 1), (void)0);
		(*file).read_bytes = read((*file).fd, (*file).str \
			+ (*file).offset, (*file).read_size);
		(*file).offset += (*file).read_bytes * ((*file).read_bytes > 0);
	}
	parsing_to_camera(file, camera, screen);
}
