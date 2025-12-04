/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabuqare  <mabuqare@student.42amman.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 14:18:42 by mabuqare          #+#    #+#             */
/*   Updated: 2025/12/04 12:06:09 by mabuqare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

int	calculate_mandelbrot(t_fractol *fractol, int max_iter, double x_offset,
		double y_offset)
{
	t_complex_num	z;
	t_complex_num	z_sq;
	t_complex_num	c;
	int				i;

	c.real = fractol->min_real + x_offset;
	c.imag = fractol->max_imag - y_offset;
	z.real = 0.0;
	z.imag = 0.0;
	i = 0;
	while (i < max_iter)
	{
		z_sq.real = z.real * z.real;
		z_sq.imag = z.imag * z.imag;
		if (z_sq.real + z_sq.imag > 4.0)
			return (i);
		z.imag = 2.0 * z.real * z.imag + c.imag;
		z.real = z_sq.real - z_sq.imag + c.real;
		i++;
	}
	return (max_iter);
}

int	calculate_julia(t_fractol *fractol, int max_iter, double x_offset,
		double y_offset)
{
	t_complex_num	z_sq;
	t_complex_num	z;
	int				i;

	z.real = fractol->min_real + x_offset;
	z.imag = fractol->max_imag - y_offset;
	i = 0;
	while (i < max_iter)
	{
		z_sq.real = z.real * z.real;
		z_sq.imag = z.imag * z.imag;
		if (z_sq.real + z_sq.imag > 4.0)
			return (i);
		z.imag = 2.0 * z.real * z.imag + fractol->julia_c.imag;
		z.real = z_sq.real - z_sq.imag + fractol->julia_c.real;
		i++;
	}
	return (max_iter);
}

int	calculate_tricorn(t_fractol *fractol, int max_iter, double x_offset,
		double y_offset)
{
	t_complex_num	z;
	t_complex_num	z_sq;
	t_complex_num	c;
	int				i;

	c.real = fractol->min_real + x_offset;
	c.imag = fractol->max_imag - y_offset;
	z.real = 0.0;
	z.imag = 0.0;
	i = 0;
	while (i < max_iter)
	{
		z_sq.real = z.real * z.real;
		z_sq.imag = z.imag * z.imag;
		if (z_sq.real + z_sq.imag > 4.0)
			return (i);
		z.imag = -2.0 * z.real * z.imag + c.imag;
		z.real = z_sq.real - z_sq.imag + c.real;
		i++;
	}
	return (max_iter);
}

int	calculate_set(t_fractol *fractol, int max_iter, double x_offset,
		double y_offset)
{
	if (fractol->type == MANDELBROT)
		return (calculate_mandelbrot(fractol, max_iter, x_offset, y_offset));
	else if (fractol->type == JULIA)
		return (calculate_julia(fractol, max_iter, x_offset, y_offset));
	else
		return (calculate_tricorn(fractol, max_iter, x_offset, y_offset));
}

void	draw_pixels(t_fractol *fractol)
{
	int		x;
	int		y;
	int		iterations;
	double	x_scale;
	double	y_scale;

	get_window_scale(fractol, &x_scale, &y_scale);
	y = -1;
	while (++y < H)
	{
		x = -1;
		while (++x < W)
		{
			iterations = calculate_set(fractol, 100, x * x_scale, y * y_scale);
			put_pixel(&fractol->mlx->img, x, y, get_color(iterations, 100,
					fractol->color_shift));
		}
	}
	mlx_put_image_to_window(fractol->mlx->connection, fractol->mlx->window,
		fractol->mlx->img.ptr, 0, 0);
}
