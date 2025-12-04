/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabuqare  <mabuqare@student.42amman.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 22:23:56 by mabuqare          #+#    #+#             */
/*   Updated: 2025/12/04 11:50:55 by mabuqare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

t_mlx_data	*alloc_mlx(void)
{
	t_mlx_data	*mlx;

	mlx = malloc(sizeof(t_mlx_data));
	if (!mlx)
		exit(1);
	return (mlx);
}

void	init_connection(t_mlx_data *mlx)
{
	mlx->connection = mlx_init();
	if (!mlx->connection)
	{
		free(mlx);
		exit(1);
	}
}

void	init_window(t_mlx_data *mlx, t_fractol *fractol)
{
	mlx->window = mlx_new_window(mlx->connection, W, H, fractol->name);
	if (!mlx->window)
	{
		mlx_destroy_display(mlx->connection);
		free(mlx->connection);
		free(mlx);
		exit(1);
	}
}

void	init_image(t_mlx_data *mlx)
{
	mlx->img.ptr = mlx_new_image(mlx->connection, W, H);
	if (!mlx->img.ptr)
	{
		mlx_destroy_window(mlx->connection, mlx->window);
		mlx_destroy_display(mlx->connection);
		free(mlx->connection);
		free(mlx);
		exit(1);
	}
	mlx->img.pexils = mlx_get_data_addr(mlx->img.ptr, &mlx->img.bpb,
			&mlx->img.line_size, &mlx->img.endian);
}

int	main(int argc, char **argv)
{
	t_fractol	fractol;

	if (parse_input(argc, argv, &fractol) == -1)
	{
		ft_putstr_fd("Error: Invalid input\n\n", 2);
		ft_putstr_fd("Usage:\n", 2);
		ft_putstr_fd("  ./fractol mandelbrot\n", 2);
		ft_putstr_fd("  ./fractol julia <real> <imag>\n", 2);
		ft_putstr_fd("  ./fractol tricorn\n", 2);
		ft_putstr_fd("\nJulia examples:\n", 2);
		ft_putstr_fd("  ./fractol julia -0.7 0.27015\n", 2);
		ft_putstr_fd("  ./fractol julia -0.835 -0.2321\n", 2);
		ft_putstr_fd("  ./fractol julia 0.285 0.01\n", 2);
		exit(1);
	}
	fractol.mlx = alloc_mlx();
	init_connection(fractol.mlx);
	init_window(fractol.mlx, &fractol);
	init_image(fractol.mlx);
	init_events(&fractol);
	draw_pixels(&fractol);
	mlx_loop(fractol.mlx->connection);
	return (0);
}
