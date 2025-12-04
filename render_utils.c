/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabuqare  <mabuqare@student.42amman.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 11:34:10 by mabuqare          #+#    #+#             */
/*   Updated: 2025/12/04 11:34:25 by mabuqare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

void	put_pixel(t_img *img, int x, int y, int color)
{
	char	*pixel;
	int		offset;

	offset = (y * img->line_size) + (x * (img->bpb / 8));
	pixel = img->pexils + offset;
	*(unsigned int *)pixel = color;
}

int	get_color(int iter, int max_iter, int shift)
{
	int	palette[16];

	palette[0] = 0x421E0F;
	palette[1] = 0x19071A;
	palette[2] = 0x09012F;
	palette[3] = 0x040449;
	palette[4] = 0x000764;
	palette[5] = 0x0C2C8A;
	palette[6] = 0x1852B1;
	palette[7] = 0x397DD1;
	palette[8] = 0x86B5E5;
	palette[9] = 0xD3ECF8;
	palette[10] = 0xF1E9BF;
	palette[11] = 0xF8C95F;
	palette[12] = 0xFFAA00;
	palette[13] = 0xCC8000;
	palette[14] = 0x995700;
	palette[15] = 0x6A3403;
	if (iter == max_iter)
		return (0x000000);
	return (palette[(iter + shift) % 16]);
}
