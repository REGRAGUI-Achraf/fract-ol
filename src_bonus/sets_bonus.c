/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sets_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aregragu <aregragu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/11 00:48:11 by aregragu          #+#    #+#             */
/*   Updated: 2025/04/17 21:51:18 by aregragu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fract_ol_bonus.h"

double	mandelbrot(t_fractol *f, double cr, double ci)
{
	int	i;

	double (zr), (zi), (tmp);
	zr = 0;
	zi = 0;
	i = 0;
	while (i < f->max_iterations)
	{
		if ((zr * zr + zi * zi) > 4.0)
			break ;
		tmp = 2 * zr * zi + ci;
		zr = zr * zr - zi * zi + cr;
		zi = tmp;
		i++;
	}
	return (i);
}

int	check_julia(char **av)
{
	int	i;

	i = 0;
	if (!av[2] || !av[3])
		return (0);
	if (!check_double(av[2]) || !check_double(av[3]))
		return (0);
	return (1);
}

double	julia(t_fractol *f, double zr, double zi)
{
	int		i;
	double	tmp;

	i = 0;
	while (i < f->max_iterations)
	{
		if ((zi * zi + zr * zr) > 4.0)
			break ;
		tmp = 2 * zr * zi + f->julia_y;
		zr = zr * zr - zi * zi + f->julia_x;
		zi = tmp;
		i++;
	}
	return (i);
}

double	tricorn(t_fractol *f, double cr, double ci)
{
	int	i;

	double (zr), (zi), (tmp);
	zr = cr;
	zi = ci;
	i = 0;
	while (i < f->max_iterations)
	{
		if ((zr * zr + zi * zi) > 4.0)
			break ;
		tmp = -2 * zr * zi + ci;
		zr = zr * zr - zi * zi + cr;
		zi = tmp;
		i++;
	}
	return (i);
}
