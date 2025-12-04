/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_input_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabuqare  <mabuqare@student.42amman.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 22:29:44 by mabuqare          #+#    #+#             */
/*   Updated: 2025/12/04 14:47:48 by mabuqare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

void	store_m(t_fractol *fractol)
{
	fractol->name = "mandelbrot";
	fractol->type = MANDELBROT;
	fractol->min_real = -2.5;
	fractol->max_real = 1.5;
	fractol->min_imag = -1.125;
	fractol->max_imag = 1.125;
}

void	store_j(t_fractol *fractol, char **argv)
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

void	store_t(t_fractol *fractol)
{
	fractol->name = "tricorn";
	fractol->type = TRICORN;
	fractol->min_real = -3.5;
	fractol->max_real = 2.5;
	fractol->min_imag = -1.6875;
	fractol->max_imag = 1.6875;
}

int	parse_input(int argc, char **argv, t_fractol *fractol)
{
	if (!ft_strncmp("mandelbrot", ft_lowcase(argv[1]), 11) && argc == 2)
	{
		store_m(fractol);
		fractol->color_shift = 0;
		return (0);
	}
	else if (!ft_strncmp("julia", ft_lowcase(argv[1]), 6) && argc == 4)
	{
		store_j(fractol, argv);
		fractol->color_shift = 0;
		return (0);
	}
	else if (!ft_strncmp("tricorn", ft_lowcase(argv[1]), 8) && argc == 2)
	{
		store_t(fractol);
		fractol->color_shift = 0;
		return (0);
	}
	return (-1);
}
