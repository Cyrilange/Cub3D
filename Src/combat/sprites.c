#include "combat.h"

const uint8_t	*sprite_pixel(const mlx_texture_t *texture,
		t_sprite sprite, int x, int y)
{
	size_t	column;
	size_t	row;

	x -= sprite.left;
	y -= sprite.top;
	if (x < 0 || y < 0 || x >= sprite.width || y >= sprite.height)
		return (NULL);
	column = (size_t)x * texture->width / sprite.width;
	row = (size_t)y * texture->height / sprite.height;
	return (&texture->pixels[(row * texture->width + column) * 4]);
}

void	put_sprite_pixel(t_game *game, int x, int y, const uint8_t *rgba)
{
	uint8_t	*dst;
	int		channel;

	if (!rgba[3])
		return ;
	dst = game->img.img->pixels + (y * game->img.img->width + x) * 4;
	if (rgba[3] == 255)
		memcpy(dst, rgba, 4);
	else
	{
		channel = -1;
		while (++channel < 3)
			dst[channel] = (rgba[channel] * rgba[3]
					+ dst[channel] * (255 - rgba[3])) / 255;
		dst[3] = 255;
	}
}

void	draw_sprite(t_game *game, const mlx_texture_t *texture, t_sprite sprite)
{
	int	x;
	int	y;

	y = (int)fmax(0, sprite.top);
	while (y < WIN_HEIGHT && y < sprite.top + sprite.height)
	{
		x = (int)fmax(0, sprite.left);
		while (x < WIN_WIDTH && x < sprite.left + sprite.width)
		{
			put_sprite_pixel(game, x, y, sprite_pixel(texture, sprite, x, y));
			x++;
		}
		y++;
	}
}

static void	draw_drone(t_game *game, t_enemy_view *view, bool hit)
{
	t_sprite		sprite;
	const uint8_t	*pixel;
	int				x;
	int				y;
	uint8_t			flash[4];

	sprite = view->sprite;
	x = (int)fmax(0, sprite.left) - 1;
	while (++x < WIN_WIDTH && x < sprite.left + sprite.width)
	{
		if (view->depth >= game->wall_depth[x])
			continue ;
		y = (int)fmax(0, sprite.top) - 1;
		while (++y < WIN_HEIGHT && y < sprite.top + sprite.height)
		{
			pixel = sprite_pixel(game->combat.drone, sprite, x, y);
			if (hit)
			{
				flash[0] = 255;
				flash[1] = (pixel[1] + 90) / 2;
				flash[2] = pixel[2] / 2;
				flash[3] = pixel[3];
				pixel = flash;
			}
			put_sprite_pixel(game, x, y, pixel);
		}
	}
}

void	draw_enemies(t_game *game, double now)
{
	t_enemy_view	*view;
	size_t			i;

	i = game->combat.visible;
	while (i > 0)
	{
		view = &game->combat.views[--i];
		if (view->enemy->health)
			draw_drone(game, view, now < view->enemy->hit_until);
	}
}
