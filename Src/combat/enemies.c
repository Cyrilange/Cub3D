#include "combat.h"

#define ENEMY_ATTACK_RANGE 0.75
#define ENEMY_SIGHT_RANGE 9.0
#define ENEMY_SPEED 1.55
#define ENEMY_RADIUS 0.26

static bool	drone_can_move(t_game *game, t_enemy *enemy, double x, double y)
{
	t_enemy	*other;
	size_t	i;

	if (!position_is_open(game, x - ENEMY_RADIUS, y - ENEMY_RADIUS)
		|| !position_is_open(game, x + ENEMY_RADIUS, y - ENEMY_RADIUS)
		|| !position_is_open(game, x - ENEMY_RADIUS, y + ENEMY_RADIUS)
		|| !position_is_open(game, x + ENEMY_RADIUS, y + ENEMY_RADIUS))
		return (false);
	i = 0;
	while (i < game->combat.count)
	{
		other = &game->combat.enemies[i++];
		if (other != enemy && other->health
			&& fabs(x - other->x) < 2 * ENEMY_RADIUS
			&& fabs(y - other->y) < 2 * ENEMY_RADIUS)
			return (false);
	}
	return (true);
}

static void	move_enemy(t_game *game, t_enemy *enemy, double now, double dt)
{
	double	dx;
	double	dy;
	double	distance;

	dx = enemy->x - game->player.pos_x;
	dy = enemy->y - game->player.pos_y;
	distance = hypot(dx, dy);
	if (distance > ENEMY_SIGHT_RANGE
		|| (distance > 0 && trace_wall(game, dx, dy) <= 1.0))
		return ;
	if (distance <= ENEMY_ATTACK_RANGE)
	{
		if (now >= game->combat.hurt_until)
		{
			game->combat.health = (int)fmax(0, game->combat.health - 20);
			game->combat.hurt_until = now + 0.65;
		}
		return ;
	}
	dx *= ENEMY_SPEED * dt / distance;
	dy *= ENEMY_SPEED * dt / distance;
	if (drone_can_move(game, enemy, enemy->x - dx, enemy->y))
		enemy->x -= dx;
	if (drone_can_move(game, enemy, enemy->x, enemy->y - dy))
		enemy->y -= dy;
}

void	update_enemies(t_game *game, double now, double dt)
{
	t_enemy	*enemy;
	size_t	i;

	i = 0;
	while (i < game->combat.count && game->combat.health)
	{
		enemy = &game->combat.enemies[i++];
		if (enemy->health)
			move_enemy(game, enemy, now, dt);
	}
}

static int	compare_depth(const void *first, const void *second)
{
	double	a;
	double	b;

	a = ((const t_enemy_view *)first)->depth;
	b = ((const t_enemy_view *)second)->depth;
	return ((a > b) - (a < b));
}

static bool	project_enemy(t_game *game, t_enemy *enemy, t_enemy_view *view)
{
	t_player	*player;
	double		dx;
	double		dy;
	double		center;

	player = &game->player;
	dx = enemy->x - player->pos_x;
	dy = enemy->y - player->pos_y;
	view->depth = dx * player->dir_x + dy * player->dir_y;
	if (view->depth < 0.08)
		return (false);
	view->sprite.height = (int)(0.80 * WIN_HEIGHT / view->depth);
	view->sprite.width = (int)(0.66 * WIN_WIDTH / (2 * FOV * view->depth));
	center = WIN_WIDTH * 0.5 * (1 + (dx * player->plan_x
				+ dy * player->plan_y) / (FOV * FOV * view->depth));
	view->sprite.left = (int)(center - view->sprite.width * 0.5);
	view->sprite.top = (int)player->horizon - view->sprite.height / 2;
	view->enemy = enemy;
	return (view->sprite.height > 0 && view->sprite.width > 0
		&& view->sprite.left < WIN_WIDTH
		&& view->sprite.left + view->sprite.width > 0
		&& view->sprite.top < WIN_HEIGHT
		&& view->sprite.top + view->sprite.height > 0);
}

void	project_enemies(t_game *game)
{
	t_combat	*combat;
	t_enemy		*enemy;
	size_t		i;

	combat = &game->combat;
	combat->visible = 0;
	i = 0;
	while (i < combat->count)
	{
		enemy = &combat->enemies[i++];
		if (enemy->health && project_enemy(game, enemy,
				&combat->views[combat->visible]))
			combat->visible++;
	}
	if (combat->visible > 1)
		qsort(combat->views, combat->visible, sizeof(*combat->views),
			compare_depth);
}
