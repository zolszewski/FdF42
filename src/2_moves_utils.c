/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   2_moves_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zoolszew <zoolszew@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/16 13:36:03 by zoolszew          #+#    #+#             */
/*   Updated: 2025/01/16 21:10:32 by zoolszew         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

void	left_right(char *keystate, t_camera *camera)
{
	if (*(keystate + XK_d))
	{
		(*camera).translat.x -= (*camera).step * (*camera).angle_y.cos;
		(*camera).translat.z += (*camera).step * (*camera).angle_y.sin;
	}
	else if (*(keystate + XK_a))
	{
		(*camera).translat.x += (*camera).step * (*camera).angle_y.cos;
		(*camera).translat.z -= (*camera).step * (*camera).angle_y.sin;
	}
}

void	up_down(char *keystate, t_camera *camera)
{
	if (*(keystate + XK_Up))
	{
		(*camera).cosin_x.cos = (*camera).savecosin.cos;
		(*camera).cosin_x.sin = (*camera).savecosin.sin;
	}
	else if (*(keystate + XK_Down))
	{
		(*camera).cosin_x.cos = (*camera).minsavecosin.cos;
		(*camera).cosin_x.sin = (*camera).minsavecosin.sin;
	}
}
