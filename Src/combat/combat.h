#ifndef COMBAT_H
# define COMBAT_H

# include "cub3D.h"

# define MAGAZINE_SIZE 30
# define PLAYER_HEALTH 100
# define ENEMY_HEALTH 3
# define SHOT_INTERVAL 0.11
# define RELOAD_DURATION 1.15

void			project_enemies(t_game *game);
void			draw_enemies(t_game *game, double now);
const uint8_t	*sprite_pixel(const mlx_texture_t *texture,
					t_sprite sprite, int x, int y);
void			draw_sprite(t_game *game, const mlx_texture_t *texture,
					t_sprite sprite);
void			put_sprite_pixel(t_game *game, int x, int y,
					const uint8_t *rgba);
void			draw_combat_hud(t_game *game, double now);

#endif
