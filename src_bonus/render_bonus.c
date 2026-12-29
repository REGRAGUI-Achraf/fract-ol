/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aregragu <aregragu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/11 00:48:04 by aregragu          #+#    #+#             */
/*   Updated: 2025/04/17 19:43:31 by aregragu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fract_ol_bonus.h"

double	scale(double unscaled_num, double new_min, double new_max,
		double old_max)
{
	return (((new_max - new_min) * (unscaled_num) / old_max) + new_min);
}

double	calculate_iterations(t_fractol *f, double pr, double pi)
{
	double	n;

	n = 0.0;
	if (!ft_strcmp(f->name, "mandelbrot"))
		n = mandelbrot(f, pr, pi);
	else if (!ft_strcmp(f->name, "julia"))
		n = julia(f, pr, pi);
	else if (!ft_strcmp(f->name, "tricorn"))
		n = tricorn(f, pr, pi);
	return (n);
}

void	my_put_pixel(t_fractol *f, int x, int y, int color)
{
	char	*pixel;

	pixel = f->data_addr + (y * f->size_line) + (x * (f->bpp / 8));
	*(int *)pixel = color;
}

int	lerp(int color1, int color2, double fraction)
{
	int (r1), (r2), (r);
	int (g1), (g2), (g);
	int (b1), (b2), (b);
	r1 = (color1 >> 16) & 0xFF;
	g1 = (color1 >> 8) & 0xFF;
	b1 = color1 & 0xFF;
	r2 = (color2 >> 16) & 0xFF;
	g2 = (color2 >> 8) & 0xFF;
	b2 = color2 & 0xFF;
	r = (int)(r1 + (r2 - r1) * fraction);
	g = (int)(g1 + (g2 - g1) * fraction);
	b = (int)(b1 + (b2 - b1) * fraction);
	return ((r << 16) | (g << 8) | b);
}

void	render(t_fractol *f)
{
	int (x), (y), (color), (idx1), (idx2);
	double (pr), (pi), (nb_iter), (t), (fraction);
	(1) && (y = -1, mlx_clear_window(f->mlx, f->win));
	while (++y < HEIGHT)
	{
		x = -1;
		while (++x < WIDTH)
		{
			pr = (scale(x, -2, 2, WIDTH) * f->zoom) + f->shift_x;
			pi = (scale(y, -2, 2, HEIGHT) * f->zoom) + f->shift_y;
			nb_iter = calculate_iterations(f, pr, pi);
			if (nb_iter >= f->max_iterations)
				color = 0x000000;
			else
			{
				t = nb_iter / f->max_iterations * (f->palette_size - 1);
				idx1 = (int)t;
				idx2 = (idx1 + 1) % f->palette_size;
				fraction = t - idx1;
				color = lerp(f->palette[idx1], f->palette[idx2], fraction);
			}
			my_put_pixel(f, x, y, color);
		}
	}
	mlx_put_image_to_window(f->mlx, f->win, f->img, 0, 0);
}
