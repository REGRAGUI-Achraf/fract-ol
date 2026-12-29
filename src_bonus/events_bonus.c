/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aregragu <aregragu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/11 00:47:17 by aregragu          #+#    #+#             */
/*   Updated: 2025/04/17 19:40:45 by aregragu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fract_ol_bonus.h"

int	key_handler(int keysym, t_fractol *f)
{
	if (keysym == XK_Escape)
		clean_exit(f);
	else if (keysym == XK_Right)
		f->shift_x += (0.5 * f->zoom);
	else if (keysym == XK_Left)
		f->shift_x -= (0.5 * f->zoom);
	else if (keysym == XK_Down)
		f->shift_y += (0.5 * f->zoom);
	else if (keysym == XK_Up)
		f->shift_y -= (0.5 * f->zoom);
	else if (keysym == XK_c)
	{
		f->i = (f->i + 1) % 10;
		init_palette(f);
	}
	else if (keysym == XK_v)
	{
		f->i = (f->i - 1 + 10) % 10;
		init_palette(f);
	}
	init_palette(f);
	render(f);
	return (0);
}

int	clean_exit(t_fractol *f)
{
	mlx_destroy_image(f->mlx, f->img);
	mlx_destroy_window(f->mlx, f->win);
	mlx_destroy_display(f->mlx);
	free(f->mlx);
	exit(0);
}

int	mouse_handler(int button, int x, int y, t_fractol *f)
{
	(void)x;
	(void)y;
	if (button == Button5)
		f->zoom *= 1.10;
	if (button == Button4)
		f->zoom *= 0.90;
	render(f);
	return (0);
}
