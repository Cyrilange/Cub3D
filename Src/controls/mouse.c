#include "cub3D.h"

#define MOUSE_YAW_SENSITIVITY 0.00075
#define MOUSE_PITCH_SENSITIVITY 0.4

static void	set_mouse_capture(t_game *game, bool capture)
{
	game->mouse.captured = capture;
	game->mouse.has_position = false;
	if (capture)
		mlx_set_cursor_mode(game->mlx, MLX_MOUSE_DISABLED);
	else
		mlx_set_cursor_mode(game->mlx, MLX_MOUSE_NORMAL);
}

static void	aim_mouse(double x, double y, void *param)
{
	t_game	*game;
	t_mouse	*mouse;

	game = param;
	mouse = &game->mouse;
	if (!mouse->captured)
		return ;
	if (mouse->has_position && !combat_finished(&game->combat))
	{
		rotate_player(&game->player, (x - mouse->x) * MOUSE_YAW_SENSITIVITY);
		tilt_player(&game->player, (mouse->y - y) * MOUSE_PITCH_SENSITIVITY);
	}
	mouse->x = x;
	mouse->y = y;
	mouse->has_position = true;
}

void	init_mouse(t_game *game)
{
	game->mouse = (t_mouse){0};
	mlx_cursor_hook(game->mlx, aim_mouse, game);
}

void	update_mouse_capture(t_game *game)
{
	bool	tab_down;

	tab_down = mlx_is_key_down(game->mlx, MLX_KEY_TAB);
	if (tab_down && !game->mouse.tab_down)
		set_mouse_capture(game, !game->mouse.captured);
	game->mouse.tab_down = tab_down;
}
