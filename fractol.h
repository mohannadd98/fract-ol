/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabuqare  <mabuqare@student.42amman.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 22:30:32 by mabuqare          #+#    #+#             */
/*   Updated: 2025/12/04 11:44:32 by mabuqare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRACTOL_H
# define FRACTOL_H

# include "minilibx-linux/mlx.h"
# include <errno.h>
# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

# define W 1280
# define H 720

# define MANDELBROT 0
# define JULIA 1
# define TRICORN 2

typedef struct s_complex_num
{
	double			real;
	double			imag;
}					t_complex_num;

typedef struct s_img
{
	void			*ptr;
	char			*pexils;
	int				bpb;
	int				line_size;
	int				endian;
}					t_img;

typedef struct s_mlx_data
{
	void			*connection;
	void			*window;
	t_img			img;
}					t_mlx_data;

typedef struct s_fractol
{
	char			*name;
	int				type;
	t_complex_num	julia_c;
	double			min_real;
	double			max_real;
	double			min_imag;
	double			max_imag;
	int				color_shift;
	t_mlx_data		*mlx;
}					t_fractol;

int					parse_input(int argc, char **argv, t_fractol *fractol);
int					ft_strncmp(const char *s1, const char *s2, size_t n);
char				*ft_lowcase(char *str);
void				ft_putstr_fd(char *s, int fd);
double				ft_atof(const char *nptr);
void				draw_pixels(t_fractol *fractol);
double				map_to_range(double x, double new_min, double new_max,
						double old_max);
void				init_events(t_fractol *fractol);
void				get_window_scale(t_fractol *fractol, double *x_scale,
						double *y_scale);
void				put_pixel(t_img *img, int x, int y, int color);
int					get_color(int iter, int max_iter, int shift);

#endif