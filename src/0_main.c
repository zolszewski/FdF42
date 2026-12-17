/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   0_main.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zoolszew <zoolszew@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 01:28:22 by zoolszew          #+#    #+#             */
/*   Updated: 2025/01/16 20:57:53 by zoolszew         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

void	putstr_mlx(t_scene *scene)
{
	mlx_string_put((*(t_scene *)scene).mlx,
		(*(t_scene *)scene).mlx_win, 50, 40, 0, "UP          : space.");
	mlx_string_put((*(t_scene *)scene).mlx,
		(*(t_scene *)scene).mlx_win, 50, 60, 0, "DOWN        : shiftL.");
	mlx_string_put((*(t_scene *)scene).mlx,
		(*(t_scene *)scene).mlx_win, 50, 80, 0, "FORWARD     : W.");
	mlx_string_put((*(t_scene *)scene).mlx,
		(*(t_scene *)scene).mlx_win, 50, 100, 0, "BACKWARD    : S.");
	mlx_string_put((*(t_scene *)scene).mlx,
		(*(t_scene *)scene).mlx_win, 50, 120, 0, "LEFT        : A.");
	mlx_string_put((*(t_scene *)scene).mlx,
		(*(t_scene *)scene).mlx_win, 50, 140, 0, "RIGHT       : D.");
	mlx_string_put((*(t_scene *)scene).mlx,
		(*(t_scene *)scene).mlx_win, 50, 160, 0, "Perspective : P.");
	mlx_string_put((*(t_scene *)scene).mlx,
		(*(t_scene *)scene).mlx_win, 50, 180, 0, "Isometrique : I.");
	mlx_string_put((*(t_scene *)scene).mlx,
		(*(t_scene *)scene).mlx_win, 50, 200, 0, "Rotation    : arrows.");
}

int	game_loop(t_scene *scene)
{
	clear(scene);
	translate_model(scene, (*scene).camera, (*scene).screen,
		(*scene).keystate);
	updatemodel_rot((*scene).camera, (*scene).keystate);
	if (*((*scene).keystate + KEYSIZE - 1))
		project_iso((*scene).camera, (*scene).screen, 0);
	else
		project((*scene).camera, (*scene).screen, 0);
	mlx_put_image_to_window(
		(*scene).mlx,
		(*scene).mlx_win,
		(*scene).img,
		0,
		0);
	putstr_mlx(scene);
	if (*((*scene).keystate + XK_Escape))
		mlx_loop_end((*scene).mlx);
	return (0);
}

int	main(int argc, char **argv, char **env)
{
	t_data			img;
	t_camera		camera;
	t_screen		screen;
	t_scene			scene;
	t_file			file;

	if (!env || *env == NULL)
		return (write(1, "empty environment\n", 18));
	if (argc != 2)
		return (write(2, "Wrong number of argument.\n", 26));
	file_parsing(*(argv + 1), &camera, &screen, &file);
	if (camera.model == NULL)
		return (1);
	if (!create_window(&img))
		return (1);
	initcamera(&camera);
	initscreen(&screen, &img);
	init_scene(&scene, &img, &camera, &screen);
	ft_input(&scene);
	mlx_mouse_move(img.mlx, img.mlx_win, WIDTH / 2, HEIGHT / 2);
	mlx_loop_hook(img.mlx, game_loop, &scene);
	mlx_loop(img.mlx);
	return (free(camera.model), 0);
}
