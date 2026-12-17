/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   3_draw_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zoolszew <zoolszew@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/16 13:38:20 by zoolszew          #+#    #+#             */
/*   Updated: 2025/01/16 21:14:36 by zoolszew         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

void	clear(t_scene *scene)
{
	int	i;

	i = 0;
	while (i < WIDTH * HEIGHT)
	{
		*((*(*scene).screen).color_buffer + i) = BACKGROUND_COLOR;
		i++;
	}
}

void	init_zoom(t_camera *camera, t_bivec3 *bivector, float *z)
{
	(*z) = (*camera).zoom / (*(bivector)).a.z;
	(*bivector).a.x = (*(bivector)).a.x * (*z);
	(*bivector).a.y = (*(bivector)).a.y * (*z);
	(*z) = (*camera).zoom / (*(bivector)).b.z;
	(*bivector).b.x = (*(bivector)).b.x * (*z);
	(*bivector).b.y = (*(bivector)).b.y * (*z);
}

int	check_offset(t_bivec3 *bivector, t_screen *screen)
{
	if (((*bivector).a.x >= -((*screen).x_offset) \
			&& (*bivector).a.x <= ((*screen).x_offset)) \
			&& ((*bivector).a.y >= -((*screen).y_offset) \
			&& (*bivector).a.y <= ((*screen).y_offset)) \
			&& ((*bivector).b.x >= -((*screen).x_offset) \
			&& (*bivector).b.x <= ((*screen).x_offset) \
			&& ((*bivector).b.y >= -((*screen).y_offset) \
			&& (*bivector).b.y <= ((*screen).y_offset))))
		return (1);
	else
		return (0);
}

void	put_pixel(int x, int y, t_screen *screen)
{
	*((*screen).color_buffer + (y + (*screen).y_offset) \
			* WIDTH + x + (*screen).x_offset) = DEFAULT_VECTOR_COLOR;
}

void	ddaline(t_bivec3 *bivec, t_screen *screen, float steps)
{
	float	xinc;
	float	yinc;
	float	dx;
	float	dy;
	int		i;

	i = 0;
	dx = (*bivec).b.x - (*bivec).a.x;
	dy = (*bivec).b.y - (*bivec).a.y;
	if (fabs(dx) > fabs(dy))
		steps = fabs(dx);
	else
		steps = fabs(dy);
	xinc = dx / steps;
	yinc = dy / steps;
	while (i <= steps)
	{
		put_pixel((int)round((*bivec).a.x), (int)round((*bivec).a.y), screen);
		(*bivec).a.x += xinc;
		(*bivec).a.y += yinc;
		++i;
	}
}
