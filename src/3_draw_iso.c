/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   3_draw_iso.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zoolszew <zoolszew@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/16 13:35:44 by zoolszew          #+#    #+#             */
/*   Updated: 2025/01/16 20:54:25 by zoolszew         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

void	rotate_iso(t_bivec3 *bivector)
{
	float	x;
	float	y;
	float	z;

	x = (*bivector).a.x * cos(-0.7854) - (*bivector).a.z * sin(-0.7854);
	z = (*bivector).a.z * cos(-0.7854) + (*bivector).a.x * sin(-0.7854);
	(*bivector).a.x = x;
	(*bivector).a.z = z;
	z = (*bivector).a.z * cos(-0.61548) - (*bivector).a.y * sin(-0.61548);
	y = (*bivector).a.y * cos(-0.61548) + (*bivector).a.z * sin(-0.61548);
	(*bivector).a.z = z;
	(*bivector).a.y = y;
	x = (*bivector).b.x * cos(-0.7854) - (*bivector).b.z * sin(-0.7854);
	z = (*bivector).b.z * cos(-0.7854) + (*bivector).b.x * sin(-0.7854);
	(*bivector).b.x = x;
	(*bivector).b.z = z;
	z = (*bivector).b.z * cos(-0.61548) - (*bivector).b.y * sin(-0.61548);
	y = (*bivector).b.y * cos(-0.61548) + (*bivector).b.z * sin(-0.61548);
	(*bivector).b.z = z;
	(*bivector).b.y = y;
}

void	project_iso(t_camera *camera, t_screen *screen, int i)
{
	float		zoom;
	t_bivec3	bivector;

	i = 0;
	while (i < (*camera).bivec_size)
	{
		if (!((*((*camera).model_t + i)).a.is_empty) \
			&& !((*((*camera).model_t + i)).b.is_empty))
		{
			rotatemodel((*camera).model_t + i, \
			&((*camera).cosin_x), &((*camera).cosin_y));
			bivector = *((*camera).model_t + i);
			rotate_iso(&bivector);
			addtranslat(&bivector, &((*camera).translat));
			rotatecamera(&bivector, camera);
			zoom = (*camera).zoom / 15;
			bivector.a.x = (bivector).a.x * zoom;
			bivector.a.y = (bivector).a.y * zoom;
			bivector.b.x = (bivector).b.x * zoom;
			bivector.b.y = (bivector).b.y * zoom;
			if (check_offset(&bivector, screen))
				ddaline(&bivector, screen, 0);
		}
		++i;
	}
}
