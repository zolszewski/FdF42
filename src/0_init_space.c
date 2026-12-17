/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   0_init_space.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zoolszew <zoolszew@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/16 13:35:23 by zoolszew          #+#    #+#             */
/*   Updated: 2025/01/16 21:16:14 by zoolszew         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

int	ft_atoi_alt(char *str, int *i)
{
	int	alt;
	int	sign;

	alt = 0;
	sign = 1;
	if (*(str + *i) == '-')
		(*i)++;
	else
		sign = -sign;
	while (*(str + *i) >= '0' && *(str + *i) <= '9')
	{
		alt = alt * 10 + *(str + *i) - '0';
		(*i)++;
	}
	return (alt * sign);
}

void	fill_camera(t_file *file, t_camera *camera, t_coord *sqr, t_cursor *c)
{
	(*((*camera).model + (*sqr).l \
		* (*file).columns + (*sqr).c)).y = ft_atoi_alt((*file).str, &(*c).i);
	(*((*camera).model + (*sqr).l * (*file).columns + (*sqr).c)).x = (*c).x;
	(*((*camera).model + (*sqr).l * (*file).columns + (*sqr).c)).z = (*c).z;
	(*((*camera).model + (*sqr).l * (*file).columns + (*sqr).c)).is_empty = 0;
	++(*c).x;
	++((*sqr).c);
}

void	from_file_to_camera(t_file *file, t_camera *camera, \
	t_coord *sqr, t_cursor *c)
{
	if (*((*file).str + (*c).i) == '\n')
	{
		while ((*sqr).c < (*file).columns)
		{
			(*((*camera).model + (*sqr).l * (*file).columns \
				+ (*sqr).c)).is_empty = 1;
			++((*sqr).c);
		}
		--(*c).z;
		++((*sqr).l);
		(*c).x = -((*file).columns / 2);
		++(*c).i;
		(*sqr).c = 0;
	}
	if ((*((*file).str + (*c).i) >= '0' && *((*file).str + (*c).i) <= '9')
		|| *((*file).str + (*c).i) == '-')
	{
		fill_camera(file, camera, sqr, c);
	}
	while (*((*file).str + (*c).i) != ' ' && *((*file).str + (*c).i) != '\n'
		&& *((*file).str + (*c).i))
			++(*c).i;
	while (*((*file).str + (*c).i) == ' ')
			++(*c).i;
}

void	fill3dspace(t_file *file, t_camera *camera, t_screen *screen)
{
	t_coord		sqr;
	t_cursor	c;

	(*camera).model = NULL;
	(*camera).model = malloc(((*file).lines * (*file).columns * sizeof(t_vec3))
			+ ((*file).lines * ((*file).columns - 1) + ((*file).lines - 1) \
				* (*file).columns) * sizeof(t_bivec3)
			+ (WIDTH * HEIGHT) * sizeof(float));
	if ((*camera).model == NULL)
		return ;
	(*camera).model_t = (t_bivec3 *)((*camera).model \
		+ ((*file).lines * (*file).columns));
	(*screen).z_buffer = (float *)((*camera).model \
		+ ((*file).lines * (*file).columns)
			+ ((*file).lines * ((*file).columns - 1) \
		+ ((*file).lines - 1) * (*file).columns));
	c.z = (*file).lines / 2;
	c.i = 0;
	sqr.l = 0;
	sqr.c = 0;
	c.x = -((*file).columns / 2);
	while (c.i < (*file).offset)
	{
		from_file_to_camera(file, camera, &sqr, &c);
	}
}
