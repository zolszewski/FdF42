/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   0_parsing.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zoolszew <zoolszew@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 01:28:33 by zoolszew          #+#    #+#             */
/*   Updated: 2025/01/16 20:53:58 by zoolszew         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

void	points_in_height(t_camera *camera, t_coord *sqr, int *i)
{
	(*sqr).c = 0;
	while ((*sqr).c < (*camera).model_width - 1)
	{
		(*((*camera).model_t + (*i))).a = *((*camera).model + (*sqr).l \
			* (*camera).model_width + (*sqr).c);
		(*((*camera).model_t + (*i))).b = *((*camera).model + (*sqr).l \
			* (*camera).model_width + (*sqr).c + 1);
		++(*sqr).c;
		++(*i);
	}
	++(*sqr).l;
}

void	points_in_width(t_camera *camera, t_coord *sqr, int *i)
{
	(*sqr).l = 0;
	while ((*sqr).l < (*camera).model_height - 1)
	{
		(*((*camera).model_t + (*i))).a = *((*camera).model + (*sqr).l \
			* (*camera).model_width + (*sqr).c);
		(*((*camera).model_t + (*i))).b = *((*camera).model + ((*sqr).l + 1) \
			* (*camera).model_width + (*sqr).c);
		++(*sqr).l;
		++(*i);
	}
	++(*sqr).c;
}

void	initbivector(t_camera *camera)
{
	int		i;
	t_coord	sqr;

	sqr.l = 0;
	i = 0;
	while (sqr.l < (*camera).model_height)
	{
		points_in_height(camera, &sqr, &i);
	}
	sqr.c = 0;
	while (sqr.c < (*camera).model_width)
	{
		points_in_width(camera, &sqr, &i);
	}
}

void	parsing_to_camera(t_file *file, t_camera *camera, \
		t_screen *screen)
{
	getmodel_size(file, camera);
	fill3dspace(file, camera, screen);
	if ((*camera).model == NULL)
		return (write_error_message("malloc failed.\n", sizeof("malloc failed.\n") - 1), free((*file).str), (void)0);
	initbivector(camera);
	free((*file).str);
}
