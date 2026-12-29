/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aregragu <aregragu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/11 00:47:43 by aregragu          #+#    #+#             */
/*   Updated: 2025/04/17 21:16:21 by aregragu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fract_ol_bonus.h"

void	launch_fractol(t_fractol *f)
{
	init(f);
	render(f);
	mlx_hook(f->win, 17, 0, clean_exit, f);
	mlx_key_hook(f->win, key_handler, f);
	mlx_mouse_hook(f->win, mouse_handler, f);
	mlx_loop(f->mlx);
}

void	usage(void)
{
	print_err("❌ Usage incorrect !\n", 0, 0);
	print_err("👉 Format correct :\n", 0, 0);
	print_err("./fractol <set_type: mandelbrot || julia || tricorn >\n", 0, 0);
	print_err("./fractol Julia <valeur_reelle> <valeur_imaginaire>\n", 0, 1);
}

int	main(int ac, char **av)
{
	t_fractol	f;

	if (ac >= 2 && ac <= 4 && (!ft_strcmp(av[1], "mandelbrot")
			|| !ft_strcmp(av[1], "julia") || !ft_strcmp(av[1], "tricorn")))
	{
		f.name = av[1];
		if (!ft_strcmp(f.name, "julia"))
		{
			if (check_julia(av))
				(1) && (f.julia_x = ft_atod(av[2])),
					(f.julia_y = ft_atod(av[3]));
			else
				usage();
		}
		else if (ac != 2 && (!ft_strcmp(av[1], "mandelbrot")
				|| !ft_strcmp(av[1], "tricorn")))
			usage();
		launch_fractol(&f);
	}
	else
		usage();
}
