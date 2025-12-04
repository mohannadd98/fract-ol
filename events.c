/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabuqare  <mabuqare@student.42amman.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 20:36:26 by mabuqare          #+#    #+#             */
/*   Updated: 2025/12/04 14:25:27 by mabuqare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static int	close_window(t_fractol *fractol)
{
	mlx_destroy_image(fractol->mlx->connection, fractol->mlx->img.ptr);
	mlx_destroy_window(fractol->mlx->connection, fractol->mlx->window);
	mlx_destroy_display(fractol->mlx->connection);
	free(fractol->mlx->connection);
	free(fractol->mlx);
	exit(0);
	return (0);
}

static void	key_code_handler(int keycode, t_fractol *fractol, double move_x,
		double move_y)
{
	if (keycode == 65307)
		close_window(fractol);
	else if (keycode == 65361)
	{
		fractol->min_real -= move_x;
		fractol->max_real -= move_x;
	}
	else if (keycode == 65363)
	{
		fractol->min_real += move_x;
		fractol->max_real += move_x;
	}
	else if (keycode == 65362)
	{
		fractol->min_imag += move_y;
		fractol->max_imag += move_y;
	}
	else if (keycode == 65364)
	{
		fractol->min_imag -= move_y;
		fractol->max_imag -= move_y;
	}
	else if (keycode == 'c')
		fractol->color_shift++;
}

static int	key_hook(int keycode, t_fractol *fractol)
{
	double	move_x;
	double	move_y;

	move_x = (fractol->max_real - fractol->min_real) * 0.1;
	move_y = (fractol->max_imag - fractol->min_imag) * 0.1;
	key_code_handler(keycode, fractol, move_x, move_y);
	draw_pixels(fractol);
	return (0);
}

static int	mouse_hook(int button, int x, int y, t_fractol *fractol)
{
	double	zoom;
	double	mouse_real;
	double	mouse_imag;

	mouse_real = map_to_range(x, fractol->min_real, fractol->max_real, W);
	mouse_imag = map_to_range(y, fractol->max_imag, fractol->min_imag, H);
	if (button == 4)
		zoom = 0.9;
	else if (button == 5)
		zoom = 1.1;
	else
		return (0);
	fractol->min_real = mouse_real + (fractol->min_real - mouse_real) * zoom;
	fractol->max_real = mouse_real + (fractol->max_real - mouse_real) * zoom;
	fractol->min_imag = mouse_imag + (fractol->min_imag - mouse_imag) * zoom;
	fractol->max_imag = mouse_imag + (fractol->max_imag - mouse_imag) * zoom;
	draw_pixels(fractol);
	return (0);
}

void	init_events(t_fractol *fractol)
{
	mlx_key_hook(fractol->mlx->window, key_hook, fractol);
	mlx_mouse_hook(fractol->mlx->window, mouse_hook, fractol);
	mlx_hook(fractol->mlx->window, 17, 0, close_window, fractol);
}
