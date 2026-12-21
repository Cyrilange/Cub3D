#include "combat.h"

static void	read_spawns(t_game *game, t_enemy *spawns)
{
	int		x;
	int		y;

	y = -1;
	while (++y < game->map.map_height)
	{
		x = -1;
		while (game->map.map[y][++x])
		{
			if (game->map.map[y][x] != 'X')
				continue ;
			if (spawns)
			{
				*spawns++ = (t_enemy){.spawn_x = x + 0.5, .spawn_y = y + 0.5};
				game->map.map[y][x] = '0';
			}
			else
				game->combat.count++;
		}
	}
}

void	init_combat(t_game *game)
{
	t_combat	*combat;

	combat = &game->combat;
	combat->start_x = game->player.pos_x;
	combat->start_y = game->player.pos_y;
	read_spawns(game, NULL);
	combat->weapon = mlx_load_png("Include/assets/weapons/automatic.png");
	if (combat->count)
	{
		combat->drone = mlx_load_png("Include/assets/enemies/drone.png");
		combat->enemies = calloc(combat->count, sizeof(*combat->enemies));
		combat->views = calloc(combat->count, sizeof(*combat->views));
		if (!combat->drone || !combat->enemies || !combat->views)
			g_error_function(game, "Error: could not initialize drones");
		read_spawns(game, combat->enemies);
	}
	if (!combat->weapon)
		g_error_function(game, "Error: could not load weapon sprite");
	reset_combat(game);
}

void	free_combat(t_combat *combat)
{
	free(combat->enemies);
	free(combat->views);
	if (combat->weapon)
		mlx_delete_texture(combat->weapon);
	if (combat->drone)
		mlx_delete_texture(combat->drone);
}

void	reset_combat(t_game *game)
{
	t_combat	*combat;
	t_enemy		*enemy;
	size_t		i;

	combat = &game->combat;
	init_player(&game->player, combat->start_x, combat->start_y,
		game->player.start_dir);
	combat->remaining = combat->count;
	combat->visible = 0;
	combat->health = PLAYER_HEALTH;
	combat->ammo = MAGAZINE_SIZE;
	combat->fire_at = 0;
	combat->reload_at = 0;
	combat->flash_until = 0;
	combat->hit_until = 0;
	combat->hurt_until = 0;
	i = 0;
	while (i < combat->count)
	{
		enemy = &combat->enemies[i++];
		enemy->x = enemy->spawn_x;
		enemy->y = enemy->spawn_y;
		enemy->health = ENEMY_HEALTH;
		enemy->hit_until = 0;
	}
}

bool	combat_finished(const t_combat *combat)
{
	return (combat->health == 0 || (combat->count && !combat->remaining));
}

static void	hit_enemy(t_game *game, double now)
{
	t_enemy_view	*view;
	size_t			i;
	const uint8_t	*pixel;

	i = 0;
	while (i < game->combat.visible)
	{
		view = &game->combat.views[i++];
		if (view->depth >= game->wall_depth[WIN_WIDTH / 2])
			return ;
		pixel = sprite_pixel(game->combat.drone, view->sprite,
				WIN_WIDTH / 2, WIN_HEIGHT / 2);
		if (!pixel || pixel[3] < 128)
			continue ;
		view->enemy->health--;
		if (!view->enemy->health)
			game->combat.remaining--;
		view->enemy->hit_until = now + 0.10;
		game->combat.hit_until = now + 0.12;
		return ;
	}
}

static void	update_weapon(t_game *game, double now)
{
	t_combat	*combat;
	bool		firing;

	combat = &game->combat;
	if (combat_finished(combat))
		return ;
	if (combat->reload_at && now < combat->reload_at)
		return ;
	if (combat->reload_at)
	{
		combat->ammo = MAGAZINE_SIZE;
		combat->reload_at = 0;
	}
	firing = (game->mouse.captured
			&& mlx_is_mouse_down(game->mlx, MLX_MOUSE_BUTTON_LEFT))
		|| mlx_is_key_down(game->mlx, MLX_KEY_SPACE);
	if (combat->ammo < MAGAZINE_SIZE && (mlx_is_key_down(game->mlx, MLX_KEY_R)
			|| (firing && !combat->ammo && now >= combat->fire_at)))
		combat->reload_at = now + RELOAD_DURATION;
	if (combat->reload_at || !firing || !combat->ammo || now < combat->fire_at)
		return ;
	combat->ammo--;
	combat->fire_at = now + SHOT_INTERVAL;
	combat->flash_until = now + 0.055;
	hit_enemy(game, now);
}

void	render_combat(t_game *game, double now)
{
	project_enemies(game);
	update_weapon(game, now);
	draw_enemies(game, now);
	draw_combat_hud(game, now);
}
