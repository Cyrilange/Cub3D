/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csalamit <csalamit@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 11:04:28 by csalamithom       #+#    #+#             */
/*   Updated: 2025/11/06 20:03:42 by csalamit         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

static void	move_player(t_game *game, double dt)
{
	game->player.move_speed = 6.0 * dt;
	game->player.rot_speed = 4.8 * dt;
	if (mlx_is_key_down(game->mlx, MLX_KEY_W))
		move_forward(game);
	if (mlx_is_key_down(game->mlx, MLX_KEY_S))
		move_backward(game);
	if (mlx_is_key_down(game->mlx, MLX_KEY_D))
		move_right(game);
	if (mlx_is_key_down(game->mlx, MLX_KEY_A))
		move_left(game);
	if (mlx_is_key_down(game->mlx, MLX_KEY_RIGHT))
		rotate_left(&game->player);
	if (mlx_is_key_down(game->mlx, MLX_KEY_LEFT))
		rotate_right(&game->player);
	if (mlx_is_key_down(game->mlx, MLX_KEY_UP))
		tilt_player(&game->player, 160.0 * dt);
	if (mlx_is_key_down(game->mlx, MLX_KEY_DOWN))
		tilt_player(&game->player, -160.0 * dt);
}

void	game_loop(void *param)
{
	t_game	*game;
	double	now;
	double	dt;

	game = (t_game *)param;
	if (mlx_is_key_down(game->mlx, MLX_KEY_ESCAPE))
		close_game(game);
	now = mlx_get_time();
	dt = fmin(game->mlx->delta_time, 1.0 / 30.0);
	if (combat_finished(&game->combat)
		&& mlx_is_key_down(game->mlx, MLX_KEY_ENTER))
		reset_combat(game);
	update_mouse_capture(game);
	if (!combat_finished(&game->combat))
	{
		move_player(game, dt);
		update_enemies(game, now, dt);
	}
	raycasting(game);
	render_combat(game, now);
}
