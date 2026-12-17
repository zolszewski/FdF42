/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   3_draw.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zoolszew <zoolszew@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/16 13:38:07 by zoolszew          #+#    #+#             */
/*   Updated: 2025/01/16 20:53:32 by zoolszew         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

void	rotatemodel(t_bivec3 *bivector, t_cosin *csx, t_cosin *csy)
{
	float	x;
	float	y;
	float	z;

	z = (*bivector).a.z * (*csx).cos - (*bivector).a.y * (*csx).sin;
	y = (*bivector).a.y * (*csx).cos + (*bivector).a.z * (*csx).sin;
	(*bivector).a.z = z;
	(*bivector).a.y = y;
	x = (*bivector).a.x * (*csy).cos - (*bivector).a.z * (*csy).sin;
	z = (*bivector).a.z * (*csy).cos + (*bivector).a.x * (*csy).sin;
	(*bivector).a.x = x;
	(*bivector).a.z = z;
	z = (*bivector).b.z * (*csx).cos - (*bivector).b.y * (*csx).sin;
	y = (*bivector).b.y * (*csx).cos + (*bivector).b.z * (*csx).sin;
	(*bivector).b.z = z;
	(*bivector).b.y = y;
	x = (*bivector).b.x * (*csy).cos - (*bivector).b.z * (*csy).sin;
	z = (*bivector).b.z * (*csy).cos + (*bivector).b.x * (*csy).sin;
	(*bivector).b.x = x;
	(*bivector).b.z = z;
}

void	addtranslat(t_bivec3 *bivector, t_vec3 *translat)
{
	(*bivector).a.x += (*translat).x;
	(*bivector).a.y += (*translat).y;
	(*bivector).a.z += (*translat).z;
	(*bivector).b.x += (*translat).x;
	(*bivector).b.y += (*translat).y;
	(*bivector).b.z += (*translat).z;
}

void	rotatecamera(t_bivec3 *bv, t_camera *camera)
{
	float	x;
	float	y;
	float	z;

	z = (*bv).a.z * (*camera).angle_y.cos + (*bv).a.x * (*camera).angle_y.sin;
	x = (*bv).a.x * (*camera).angle_y.cos - (*bv).a.z * (*camera).angle_y.sin;
	(*bv).a.z = z;
	(*bv).a.x = x;
	z = (*bv).b.z * (*camera).angle_y.cos + (*bv).b.x * (*camera).angle_y.sin;
	x = (*bv).b.x * (*camera).angle_y.cos - (*bv).b.z * (*camera).angle_y.sin;
	(*bv).b.z = z;
	(*bv).b.x = x;
	z = (*bv).a.z * (*camera).angle_x.cos - (*bv).a.y * (*camera).angle_x.sin;
	y = (*bv).a.y * (*camera).angle_x.cos + (*bv).a.z * (*camera).angle_x.sin;
	(*bv).a.z = z;
	(*bv).a.y = y;
	z = (*bv).b.z * (*camera).angle_x.cos - (*bv).b.y * (*camera).angle_x.sin;
	y = (*bv).b.y * (*camera).angle_x.cos + (*bv).b.z * (*camera).angle_x.sin;
	(*bv).b.z = z;
	(*bv).b.y = y;
}

void	project(t_camera *camera, t_screen *screen, int i)
{
	float		z;
	t_bivec3	bivector;

	i = 0;
	while (i < (*camera).bivec_size)
	{
		if (!((*((*camera).model_t + i)).a.is_empty) \
			&& !((*((*camera).model_t + i)).b.is_empty))
		{
			rotatemodel((*camera).model_t + i, &((*camera).cosin_x), \
				&((*camera).cosin_y));
			bivector = *((*camera).model_t + i);
			addtranslat(&bivector, &((*camera).translat));
			rotatecamera(&bivector, camera);
			if (((bivector).a.z) > ZMIN && ((bivector).b.z) > ZMIN)
			{
				init_zoom(camera, &bivector, &z);
				if (check_offset(&bivector, screen))
					ddaline(&bivector, screen, 0);
			}
		}
		++i;
	}
}

void	draw_square(t_scene *scene, int size, t_vec2 cursor)
{
	t_screen	*screen;
	int			x;
	int			y;

	screen = (*scene).screen;
	y = (*screen).y_offset - size + cursor.y;
	size = (size >> 1) + ((size <= 1) >> 1);
	while (y < (*screen).y_offset + size + cursor.y)
	{
		if ((y < HEIGHT) && (y > -1))
		{
			x = (*screen).x_offset - size + cursor.x;
			while (x < (*screen).x_offset + size + cursor.x)
			{
				if ((x < WIDTH) && (x > -1))
					*((*(*scene).screen).color_buffer \
						+ y * WIDTH + x) = 0x0000ff00;
				++x;
			}
		}
		++y;
	}
}
