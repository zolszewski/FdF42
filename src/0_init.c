/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   0_init.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zoolszew <zoolszew@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/16 13:37:31 by zoolszew          #+#    #+#             */
/*   Updated: 2025/01/16 21:14:00 by zoolszew         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

void	initcamera(t_camera *camera)
{
	(*camera).step = ((float)STEP) * (((float)((*camera).model_height)
				/ (float)REF_MODEF_DEPTH));
	(*camera).zoom = ZOOM;
	(*camera).focal_dist = FOCAL_DISTANCE;
	((*camera).model_rot).x = 0;
	((*camera).model_rot).y = 0;
	((*camera).model_rot).z = 0;
	((*camera).translat).x = X;
	((*camera).translat).y = Y;
	(*camera).angle_x.cos = 1;
	(*camera).angle_x.sin = 1;
	(*camera).angle_y.cos = 1;
	(*camera).angle_y.sin = 1;
	(*camera).savecosin.cos = cos(ROTATION_MODEL_STEP);
	(*camera).savecosin.sin = sin(ROTATION_MODEL_STEP);
	(*camera).minsavecosin.cos = cos(-ROTATION_MODEL_STEP);
	(*camera).minsavecosin.sin = sin(-ROTATION_MODEL_STEP);
}

void	initscreen(t_screen *screen, t_data *img)
{
	(*screen).color_buffer = (*img).addr;
	(*screen).x_offset = WIDTH / 2;
	(*screen).y_offset = HEIGHT / 2;
	((*screen).cursor).x = 0;
	((*screen).cursor).y = 0;
}

void	init_scene(t_scene *scene, t_data *img,
	t_camera *camera, t_screen *screen)
{
	int	i;

	((*scene).mouse_coord).x = 0;
	((*scene).mouse_coord).y = 0;
	(*scene).camera = camera;
	(*scene).screen = screen;
	(*scene).mlx = (*img).mlx;
	(*scene).mlx_win = (*img).mlx_win;
	(*scene).img = (*img).img;
	i = 0;
	while (i < KEYSIZE)
		*(((*scene).keystate) + i++) = 0;
	i = 0;
	while (i < STR_SIZE)
		*(((*scene).str) + i++) = 0;
}
