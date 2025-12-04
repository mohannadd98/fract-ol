/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   math_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabuqare  <mabuqare@student.42amman.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 13:18:42 by mabuqare          #+#    #+#             */
/*   Updated: 2025/12/04 09:48:02 by mabuqare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

double	map_to_range(double x, double new_min, double new_max, double old_max)
{
	double	old_range;
	double	new_range;
	double	percent;

	old_range = old_max - 0;
	new_range = new_max - new_min;
	percent = (x) / old_range;
	return ((percent * new_range) + new_min);
}

void	get_window_scale(t_fractol *fractol, double *x_scale, double *y_scale)
{
	*x_scale = (fractol->max_real - fractol->min_real) / W;
	*y_scale = (fractol->max_imag - fractol->min_imag) / H;
}
