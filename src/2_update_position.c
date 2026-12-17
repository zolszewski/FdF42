/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   2_update_position.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zoolszew <zoolszew@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/16 13:36:58 by zoolszew          #+#    #+#             */
/*   Updated: 2025/01/16 21:03:06 by zoolszew         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

void	updatemodel_rot(t_camera *camera, char *keystate)
{
	if (*(keystate + XK_Right))
	{
		(*camera).cosin_y.cos = (*camera).savecosin.cos;
		(*camera).cosin_y.sin = (*camera).savecosin.sin;
	}
	else if (*(keystate + XK_Left))
	{
		(*camera).cosin_y.cos = (*camera).minsavecosin.cos;
		(*camera).cosin_y.sin = (*camera).minsavecosin.sin;
	}
	else
	{
		(*camera).cosin_y.cos = 1;
		(*camera).cosin_y.sin = 0;
	}
	if (*(keystate + XK_Up) || *(keystate + XK_Down))
	{
		up_down(keystate, camera);
	}
	else
	{
		(*camera).cosin_x.cos = 1;
		(*camera).cosin_x.sin = 0;
	}
}

void	init_angle(t_scene *scene, t_camera *camera, t_screen *screen)
{
	(*camera).angle_y.value = (((*scene).mouse_coord.x \
		- (*screen).x_offset) * M_PI) / (*screen).x_offset;
	(*camera).angle_y.cos = cos((*camera).angle_y.value);
	(*camera).angle_y.sin = sin((*camera).angle_y.value);
	(*camera).angle_x.value = -(((*scene).mouse_coord.y \
		- (*screen).y_offset) * 1.5708) / (*screen).y_offset;
	(*camera).angle_x.cos = cos((*camera).angle_x.value);
	(*camera).angle_x.sin = sin((*camera).angle_x.value);
}

void	translate_model(t_scene *scene, t_camera *camera, \
		t_screen *screen, char *keystate)
{
	init_angle(scene, camera, screen);
	if (*(keystate + XK_KP_Add))
		(*camera).zoom += ZOOM_STEP;
	else if (*(keystate + XK_KP_Subtract))
		(*camera).zoom -= ZOOM_STEP;
	if (*(keystate + XK_w))
	{
		(*camera).translat.z -= (*camera).step * (*camera).angle_y.cos;
		(*camera).translat.x -= (*camera).step * (*camera).angle_y.sin;
	}
	else if (*(keystate + XK_s))
	{
		(*camera).translat.z += (*camera).step * (*camera).angle_y.cos;
		(*camera).translat.x += (*camera).step * (*camera).angle_y.sin;
	}
	if (*(keystate + XK_d) || *(keystate + XK_a))
	{
		left_right(keystate, camera);
	}
	if (*(keystate + XK_space))
		(*camera).translat.y += (*camera).step;
	else if (*(keystate + XK_Shift_L))
		(*camera).translat.y -= (*camera).step;
}
