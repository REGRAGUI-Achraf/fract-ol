/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fract_ol_bonus.h                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aregragu <aregragu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/11 00:47:28 by aregragu          #+#    #+#             */
/*   Updated: 2025/04/17 19:42:23 by aregragu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRACT_OL_BONUS_H
# define FRACT_OL_BONUS_H

# define WIDTH 800
# define HEIGHT 800

# define BLACK 0x000000
# define BLUE 0x3300FF
# define MAGENTA 0xFF00FF
# define RED 0xFF0000
# define ORANGE 0xFF6600
# define YELLOW 0xFFFF00
# define DARK_BLUE 0x000033
# define CYAN 0x00FFFF
# define WHITE 0xFFFFFF
# define GREEN 0x00FF00
# define DARK_GREEN 0x002200
# define MEDIUM_GREEN 0x005500
# define LIGHT_GREEN 0x008800
# define BRIGHT_GREEN 0x00BB00
# define PURPLE 0x4B0082
# define INDIGO 0x8A2BE2
# define GOLD 0xFFD700
# define BROWN 0x332200
# define TAN 0x664400
# define LIGHT_BROWN 0x996600
# define BEIGE 0xCC8800
# define LIGHT_BEIGE 0xFFAA00

# include "/usr/include/minilibx-linux/minilibx-linux/mlx.h"
# include <X11/X.h>
# include <X11/keysym.h>
# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_fractol
{
	char	*name;
	void	*mlx;
	void	*win;
	void	*img;
	char	*data_addr;
	int		bpp;
	int		size_line;
	int		endian;
	int		max_iterations;
	double	shift_x;
	double	shift_y;
	double	zoom;
	double	julia_x;
	double	julia_y;
	int		*palette;
	int		palette_size;
	int		i;
}			t_fractol;

int			ft_strcmp(char *s1, char *s2);
void		init(t_fractol *f);
void		render(t_fractol *f);
double		julia(t_fractol *f, double zr, double zi);
void		print_err(char *mess, int is_syscall_func, int x);
double		mandelbrot(t_fractol *f, double cr, double ci);
double		tricorn(t_fractol *f, double cr, double ci);
double		ft_atod(char *s);
int			key_handler(int keysym, t_fractol *f);
int			mouse_handler(int button, int x, int y, t_fractol *f);
double		scale(double unscaled_num, double new_min, double new_max,
				double old_max);
int			clean_exit(t_fractol *f);
int			check_julia(char **av);
void		ft_putstr_fd(char *s, int fd);
int			check_double(char *av);

void		init_palette(t_fractol *f);
#endif
