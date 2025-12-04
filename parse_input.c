/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_input.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabuqare  <mabuqare@student.42amman.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 22:29:44 by mabuqare          #+#    #+#             */
/*   Updated: 2025/12/03 20:07:59 by mabuqare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

void	store_fractol_data(t_fractol *fractol, int fractol_type, char **argv)
{
	if (fractol_type == MANDELBROT)
	{
		fractol->name = "mandelbrot";
		fractol->type = MANDELBROT;
		fractol->min_real = -2.5;
		fractol->max_real = 1.5;
		fractol->min_imag = -1.125;
		fractol->max_imag = 1.125;
	}
	else if (fractol_type == JULIA)
	{
		fractol->name = "julia";
		fractol->type = JULIA;
		fractol->julia_c.real = ft_atof(argv[2]);
		fractol->julia_c.imag = ft_atof(argv[3]);
		fractol->min_real = -2.0;
		fractol->max_real = 2.0;
		fractol->min_imag = -1.125;
		fractol->max_imag = 1.125;
	}
	fractol->color_shift = 0;
}

int	parse_input(int argc, char **argv, t_fractol *fractol)
{
	if (!ft_strncmp("mandelbrot", ft_lowcase(argv[1]), 11) && argc == 2)
	{
		store_fractol_data(fractol, MANDELBROT, argv);
		return (0);
	}
	else if (!ft_strncmp("julia", ft_lowcase(argv[1]), 6) && argc == 4)
	{
		store_fractol_data(fractol, JULIA, argv);
		return (0);
	}
	return (-1);
}
