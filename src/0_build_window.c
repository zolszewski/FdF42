/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   0_build_window.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zoolszew <zoolszew@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 04:37:53 by zoolszew          #+#    #+#             */
/*   Updated: 2025/01/16 20:54:19 by zoolszew         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

int	create_window(t_data *img)
{
	(*img).mlx = mlx_init();
	if ((*img).mlx == NULL)
		return (0);
	(*img).mlx_win = mlx_new_window((*img).mlx, WIDTH, HEIGHT, "projet_z");
	if ((*img).mlx_win == NULL)
		return (0);
	(*img).img = mlx_new_image((*img).mlx, WIDTH, HEIGHT);
	if ((*img).img == NULL)
		return (0);
	(*img).addr = (int *)mlx_get_data_addr(
			(*img).img,
			&((*img).bits_per_pixel),
			&((*img).line_length),
			&((*img).endian));
	return (1);
}
