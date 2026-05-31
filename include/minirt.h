/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minirt.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 22:40:21 by yanli             #+#    #+#             */
/*   Updated: 2025/09/01 11:39:39 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_H
# define MINIRT_H

# ifndef _DEFAULT_SOURCE
#  define _DEFAULT_SOURCE
# endif /* _DEFAULT_SOURCE */

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 50000
# endif /* BUFFER_SIZE */

# ifndef CONST_MINIRT
#  define CONST_MINIRT
#  define EPS 1e-9
#  define T_MIN 1e-4
#  define INF 1e30
#  define PI 3.14159265358
#  define WIN_WIDTH 1920
#  define WIN_HEIGHT 1080
#  define SPEC_STRENGTH 0.75
#  define SPEC_POWER 60.0
#  define CDISR_ENABLED 1
#  define CDISR_DARK 0.20
#  define CDISR_U 12
#  define CDISR_V 6
# endif /* CONST_MINIRT */

# ifndef KEY_BINDING_MINIRT
#  define KEY_BINDING_MINIRT
#  define KEY_ESC 65307
#  define X_EVENT_DESTROY 17
#  define HAVE_DESTROY_DISPLAY 1
# endif /* KEY_BINDING_MINIRT */

# include <stddef.h>
# include <stdio.h>
# include <unistd.h>
# include <fcntl.h>
# include <stdlib.h>
# include <string.h>
# include <errno.h>
# include <math.h>
# include <sys/mman.h>
# include <X11/Xlib.h>
# include <X11/Xutil.h>
# include <sys/ipc.h>
# include <sys/shm.h>
# include <X11/extensions/XShm.h>
# include <X11/XKBlib.h>
# include <X11/X.h>
# include <X11/keysym.h>
# include "libft.h"
# include "msg.h"
# include "mlx.h"

/* General vector 3D */
typedef struct s_vec
{
	double	x;
	double	y;
	double	z;
}				t_vec;

/* General RGB color */
typedef struct s_rgb
{
	size_t	r;
	size_t	g;
	size_t	b;
}				t_rgb;

/* list of object types */
typedef enum e_obj_type
{
	ambient,
	camera,
	light,
	sphere,
	plane,
	cylinder,
	cone
}			t_obj_type;

/* config for ambient lighting */
typedef struct s_al
{
	double	range;
	t_rgb	c;
}				t_al;

/* t_cam: This one is used by parser */
typedef struct s_cam
{
	double	x;
	double	y;
	double	z;
	t_vec	vec;
	size_t	fov;	
}				t_cam;

/* t_cam2: This one is used by scene */
typedef struct s_cam2
{
	t_vec	pos;
	t_vec	dir;
	double	fov_deg;
	t_vec	right;
	t_vec	up;
	t_vec	forward;
	double	vp_half_w;
	double	vp_half_h;
	int		img_w;
	int		img_h;
	double	inv_w;
	double	inv_h;
}				t_cam2;

typedef struct s_light
{
	double	x;
	double	y;
	double	z;
	double	bright;
	t_vec	vec;
	t_rgb	c;
}				t_light;

typedef struct s_sp
{
	double	x;
	double	y;
	double	z;
	double	dia;
	t_vec	vec;
	t_rgb	c;
}				t_sp;

typedef struct s_pl
{
	double	x;
	double	y;
	double	z;
	t_vec	vec;
	t_rgb	c;
}				t_pl;

typedef struct s_cy
{
	double	x;
	double	y;
	double	z;
	t_vec	vec;
	double	dia;
	double	h;
	t_rgb	c;
}				t_cy;

typedef struct s_qd
{
	double	x;
	double	y;
	double	z;
	double	dia;
	double	h;
	t_vec	vec;
	t_rgb	c;
}				t_qd;

/* config used by the parser */
typedef struct s_map
{
	t_al	al_cfg;
	t_cam	cam_cfg;
	t_light	**l_cfg;
	size_t	al_pstate;
	size_t	cam_pstate;
	size_t	l_pstate;
	t_sp	**sp_cfg;
	t_pl	**pl_cfg;
	t_cy	**cy_cfg;
	t_qd	**qd_cfg;
	size_t	al_count;
	size_t	cam_count;
	size_t	l_count;
	size_t	l_index;
	size_t	sp_count;
	size_t	sp_index;
	size_t	sp_pstate;
	size_t	pl_count;
	size_t	pl_index;
	size_t	pl_pstate;
	size_t	cy_count;
	size_t	cy_index;
	size_t	cy_pstate;
	size_t	qd_count;
	size_t	qd_index;
	size_t	qd_pstate;
	int		fd;
	ssize_t	read;
	char	buf[BUFFER_SIZE + 1];
	char	*line;
	int		map_wrong;
	ssize_t	i;
	ssize_t	j;
	ssize_t	k;
}				t_map;

typedef struct s_ray
{
	t_vec	orig;
	t_vec	dir;
}				t_ray;

typedef struct s_img
{
	void	*mlx;
	void	*ptr;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
	int		w;
	int		h;
}			t_img;

typedef struct s_app
{
	void	*mlx;
	void	*win;
	t_img	img;
	t_cam2	cam;
	int		w;
	int		h;
}			t_app;

/*	hit means a ray intersected something. nothing hit = nothing visible
	p = raw hit, n = normalized hit;
*/
typedef struct s_hit
{
	double		t;
	t_vec		p;
	t_vec		n;
	t_rgb		c;
	int			inside;
	void		*obj;
	t_obj_type	type;
}				t_hit;

/*	config used by build_basis()
	f = forward, r = right, u = up, temp = temporary;
*/
typedef struct s_basis
{
	t_vec	f;
	t_vec	r;
	t_vec	u;
	t_vec	temp;
}				t_basis;

/*	config used by solve_quadratic()
	this one is purely mathmathical
*/
typedef struct s_quadratic
{
	double	a;
	double	b;
	double	c;
	double	t0;
	double	t1;
	double	d;
	double	s;
	double	q;
	double	temp;
}				t_quadratic;

/* config used by hit_cylinder() */
typedef struct s_ray_cy
{
	t_vec	centre;
	t_vec	axis;
	t_vec	ctop;
	t_vec	cbot;
	t_vec	n;
	double	rt;
	double	t;
	double	rad;
	int		valid;
}				t_ray_cy;

/* config used by hit_cone() */
typedef struct s_ray_cone
{
	t_vec	apex;
	t_vec	axis;
	t_vec	v;
	t_vec	n;
	double	k;
	double	t;
	double	ca;
	double	da;
	double	va;
}				t_ray_cone;

/* config used by shade_point() */
typedef struct s_shade
{
	t_vec	albedo;
	size_t	i;
	t_vec	total;
	t_vec	light_c;
	t_vec	light_pos;
	t_vec	unit_light;
	double	ndotl;
	int		shadowed;
	t_vec	unit_view;
	t_vec	reflect;
}				t_shade;

/* config used by colour_disruption() for sphere */
typedef struct s_cdisr_sp
{
	t_sp	*sp;
	t_vec	c;
	t_vec	c_hit;
	t_vec	nc_hit;
	double	u;
	double	v;
	long	int_u;
	long	int_v;
}				t_cdisr_sp;

/* op.c */
t_vec	v_add(t_vec a, t_vec b);
t_vec	v_minus(t_vec a, t_vec b);
t_vec	v_scale(t_vec a, double s);
double	v_dot(t_vec a, t_vec b);
double	v_len(t_vec a);

/* op2.c */
t_vec	v_cross(t_vec a, t_vec b);
t_vec	v_norm(t_vec a);
double	clamp(double value, double low, double high);
t_vec	v_proj_on_vec(t_vec v, t_vec u);
t_vec	v_reject_from_vec(t_vec v, t_vec u);

/* cam.c */
int		cam_build(t_cam2 *cam, int w, int h);
t_ray	pixel_to_ray(t_cam2 *cam, int x, int y);
int		build_basis(t_vec forward, t_vec *right, t_vec *up);
int		cam_from_map(t_cam2 *dest, t_cam *src);

/* error.c */
void	ft_error_exit(char *s, t_map *map);

/* map_parser.c */
int		map_parser(t_map *map);
void	count_ambient(t_map *map);
void	count_cam(t_map *map);
void	count_light(t_map *map);
int		count_sp(t_map *map);

/* map_parser2.c */
int		count_pl(t_map *map);
int		count_cy(t_map *map);
void	ft_allocate_cfg(t_map *map);
void	ft_allocate_sp(t_map *map);
void	ft_allocate_pl(t_map *map);

/* map_parser3.c */
void	ft_allocate_cy(t_map *map);
void	ft_parse_cfg(t_map *map);
void	ft_parse_ambient(t_map *map);
void	ft_parse_cam(t_map *map);

/* map_parser4.c */
void	parse_al_pos_double(t_map *map);
void	parse_al_pos_int(t_map *map);
void	parse_cam_xyz(t_map *map);
void	parse_cam_vec(t_map *map);
void	parse_cam_fov(t_map *map);

/* map_parser5.c */
void	ft_parse_light(t_map *map);

/* map_parser6.c */
void	ft_parse_sp(t_map *map);

/* map_parser7.c */
void	ft_parse_pl(t_map *map);

/* map_parser8.c */
void	ft_parse_cy(t_map *map);

/* map_parser9.c */
void	parse_cy_h(t_map *map);
void	parse_cy_rgb(t_map *map);

/* map_parser10.c */
void	ft_parse_qd(t_map *map);

/* map_parser11.c */
void	parse_qd_h(t_map *map);
void	parse_qd_rgb(t_map *map);
int		count_qd(t_map *map);
void	ft_allocate_qd(t_map *map);

/* map_parser12.c */
void	ft_allocate_l(t_map *map);

/* init.c */
int		ft_init(int argc, char **argv, char **envp, t_map *map);

/* hit.c */
int		hit_sphere(t_ray *r, t_sp *sp, t_hit *hit_result);
int		hit_cylinder(t_ray *r, t_cy *cy, t_hit *hit_result);
int		hit_scene(t_ray *r, t_map *map, t_hit *hit_final);

/* hit2.c */
int		hit_cy_cap(t_ray *r, t_vec cc, t_vec n, t_ray_cy *s);
int		hit_cy_side(t_ray *r, t_cy *cy, t_ray_cy *s);
int		hit_plane(t_ray *r, t_pl *pl, t_hit *hit_result);
int		hit_cone(t_ray *r, t_qd *qd, t_hit *hit_result);

/* app.c */
int		app_init(t_app *app, int w, int h);
void	app_end(t_app *app);

/* image.c */
int		img_init(t_img *img, void *mlx, int w, int h);
void	img_put_pixel(t_img *img, int x, int y, t_rgb c);

/* hook.c */
int		on_key(int keycode, void *param);
int		on_destroy(void *param);
void	exit_app(t_app *app, int code);

/* render.c */
void	render(t_app *app, t_map *map);
t_rgb	bg_colour(void);
int		is_shadowed(t_map *map, t_vec p, t_vec n, t_vec lpos);
t_rgb	shade_point(t_map *map, t_hit *hit);

/* render2.c */
void	add_diffuse(t_shade *cfg, t_map *map, t_hit *hit);
void	add_specular(t_shade *cfg, t_map *map, t_hit *hit);
void	colour_disruption(t_shade *s, t_hit *hit);

/* render3.c */
void	cdisr_sp(t_shade *s, t_hit *hit);

/* sanitizer.c */
int		map_sanitizer(char *pathname, t_map *map);
int		filename_sanitizer(char *pathname);
int		rgb_sanitizer(int n);
int		vec_sanitizer(double n);
int		al_sanitizer(double n);

/* utils.c */
t_vec	v_fill(double x, double y, double z);
int		solve_quadratic(t_quadratic *cfg);
t_vec	rgb_to_unit(t_rgb c);
t_rgb	unit_to_rgb(t_vec v);
t_vec	c_multi(t_vec a, t_vec b);

/* clean.c */
void	ft_clean_all(t_map *map);

#endif /* MINIRT_H */
