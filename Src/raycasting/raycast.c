/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csalamit <csalamit@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 11:14:25 by csalamit          #+#    #+#             */
/*   Updated: 2025/10/28 13:46:47 by csalamit         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

static inline void	perform_dda(t_game *game, t_ray *ray)
{
	while (!ray->hit)
	{
		if (ray->side_dist_x < ray->side_dist_y)
		{
			ray->perp_wall_dist = ray->side_dist_x;
			ray->side_dist_x += ray->delta_dist_x;
			ray->map_x += ray->step_x;
			ray->side = 0;
		}
		else
		{
			ray->perp_wall_dist = ray->side_dist_y;
			ray->side_dist_y += ray->delta_dist_y;
			ray->map_y += ray->step_y;
			ray->side = 1;
		}
		if (!position_is_open(game, ray->map_x, ray->map_y))
			ray->hit = 1;
	}
}

double	trace_wall(t_game *game, double dx, double dy)
{
	t_ray	ray;

	init_ray(&ray, game, dx, dy);
	init_ray_step(&ray, game);
	perform_dda(game, &ray);
	return (ray.perp_wall_dist);
}

static inline void	calc_wall_height(t_ray *ray, int horizon)
{
	ray->line_height = (int)(WIN_HEIGHT / fmax(ray->perp_wall_dist, 0.01));
	ray->draw_start = horizon - ray->line_height / 2;
	if (ray->draw_start < 0)
		ray->draw_start = 0;
	ray->draw_end = horizon + ray->line_height / 2;
	if (ray->draw_end > WIN_HEIGHT)
		ray->draw_end = WIN_HEIGHT;
}

void	raycasting(t_game *game)
{
	int		x;
	t_ray	ray;
	double	camera_x;

	x = 0;
	draw_surfaces(game);
	while (x < WIN_WIDTH)
	{
		camera_x = 2 * x / (double)WIN_WIDTH - 1;
		init_ray(&ray, game, game->player.dir_x + game->player.plan_x
			* camera_x, game->player.dir_y + game->player.plan_y * camera_x);
		init_ray_step(&ray, game);
		perform_dda(game, &ray);
		game->wall_depth[x] = ray.perp_wall_dist;
		calc_wall_height(&ray, (int)game->player.horizon);
		draw_ray_column(game, x, &ray);
		x++;
	}
}
