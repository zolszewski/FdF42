/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   0_get_size_map.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zoolszew <zoolszew@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/16 13:34:39 by zoolszew          #+#    #+#             */
/*   Updated: 2025/01/16 20:54:16 by zoolszew         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

void	set_size_camera(t_camera *camera, t_file *file)
{
	(*camera).bivec_size = (*file).lines * ((*file).columns - 1)
		+ ((*file).lines - 1) * (*file).columns;
	(*camera).model_size = (*file).lines * (*file).columns;
	(*camera).model_width = (*file).columns;
	(*camera).model_height = (*file).lines;
	((*camera).translat).z = (*file).lines / 2;
}

void	get_lines(t_file *file, int *i, int *len)
{
	++((*file).lines);
	++(*i);
	if ((*len) > (*file).columns)
		(*file).columns = (*len);
	(*len) = 0;
}

void	get_size_numbers(t_file *file, int *i, int *len)
{
	++((*file).model_size);
	++(*len);
	while ((*((*file).str + (*i)) >= '0' \
		&& *((*file).str + (*i)) <= '9') || *((*file).str + (*i)) == '-')
			++(*i);
}

void	getmodel_size(t_file *file, t_camera *camera)
{
	int		i;
	int		len;

	i = 0;
	len = 0;
	while (i < (*file).offset)
	{
		if (*((*file).str + i) == '\n')
		{
			get_lines(file, &i, &len);
		}
		if ((*((*file).str + i) >= '0' && *((*file).str + i) <= '9') \
			|| *((*file).str + i) == '-')
		{
			get_size_numbers(file, &i, &len);
		}
		while (*((*file).str + i) != ' ' && *((*file).str + i) != '\n' \
			&& *((*file).str + i))
				++i;
		while (*((*file).str + i) == ' ')
				++i;
	}
	set_size_camera(camera, file);
}
