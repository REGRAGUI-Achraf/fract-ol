/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aregragu <aregragu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/11 00:47:50 by aregragu          #+#    #+#             */
/*   Updated: 2025/04/17 19:26:37 by aregragu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fract_ol_bonus.h"

void	print_err(char *mess, int is_syscall_func, int x)
{
	if (!is_syscall_func)
		ft_putstr_fd(mess, 2);
	else
		perror(mess);
	if (x)
		exit(1);
}

void	init_palette(t_fractol *f)
{
	static int	palettes[10][6] = {{BLACK, BLUE, MAGENTA, RED, ORANGE, YELLOW},
	{DARK_BLUE, BLUE, CYAN, WHITE}, {MAGENTA, GREEN, YELLOW, RED, BLUE},
	{DARK_GREEN, MEDIUM_GREEN, LIGHT_GREEN, BRIGHT_GREEN, GREEN},
	{PURPLE, INDIGO, RED, GOLD, WHITE}, {BLACK, PURPLE, INDIGO, CYAN,
		WHITE}, {GREEN, MAGENTA, BLUE, RED, YELLOW}, {BLACK, BROWN, TAN,
		LIGHT_BROWN, BEIGE, LIGHT_BEIGE}, {RED, ORANGE, YELLOW, GREEN, BLUE,
		PURPLE}, {WHITE, CYAN, MAGENTA, DARK_BLUE, DARK_GREEN, BROWN}};
	static int	palette_sizes[10] = {6, 4, 5, 5, 5, 5, 5, 6, 6, 6};

	if (f->i >= 0 && f->i < 10)
	{
		f->palette = palettes[f->i];
		f->palette_size = palette_sizes[f->i];
	}
}

void	init(t_fractol *f)
{
	f->mlx = mlx_init();
	if (!f->mlx)
		print_err("Failed to connect to the graphics server.", 0, 1);
	f->win = mlx_new_window(f->mlx, WIDTH, HEIGHT, "Fract-ol");
	if (!f->win)
	{
		mlx_destroy_display(f->mlx);
		free(f->mlx);
		print_err("Failed to initialize the window.", 0, 1);
	}
	f->img = mlx_new_image(f->mlx, WIDTH, HEIGHT);
	if (!f->img)
	{
		mlx_destroy_display(f->mlx);
		mlx_destroy_window(f->win, f->mlx);
		free(f->mlx);
		print_err("Failed to create the image.", 0, 1);
	}
	f->data_addr = mlx_get_data_addr(f->img, &f->bpp, &f->size_line,
			&f->endian);
	f->i = 0;
	f->zoom = 1.0;
	f->max_iterations = 100;
	(1) && (f->shift_x = 0.0, f->shift_y = 0.0);
	init_palette(f);
}
