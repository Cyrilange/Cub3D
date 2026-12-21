#include "cub3D.h"

#define TILE_SPAN 2.0
#define TILES_FADE_DISTANCE 36.0

typedef struct s_surface_ray
{
	double	x;
	double	y;
	double	step_x;
	double	step_y;
}	t_surface_ray;

static void	fill_row(uint8_t *row, uint32_t color)
{
	const uint8_t	pixel[4] = {color >> 24, color >> 16, color >> 8, color};
	int				x;

	x = 0;
	while (x++ < WIN_WIDTH)
	{
		memcpy(row, pixel, 4);
		row += 4;
	}
}

static uint32_t	sky_color(uint32_t color, double height)
{
	uint32_t	deep_sky;
	uint32_t	r;
	uint32_t	g;
	uint32_t	b;

	deep_sky = 0x425D79FF;
	r = (uint32_t)((color >> 24) * (1 - height) + (deep_sky >> 24) * height);
	g = (uint32_t)(((color >> 16) & 255) * (1 - height)
			+ ((deep_sky >> 16) & 255) * height);
	b = (uint32_t)(((color >> 8) & 255) * (1 - height)
			+ ((deep_sky >> 8) & 255) * height);
	return (r << 24 | g << 16 | b << 8 | 255);
}

static t_surface_ray	plane_ray(const t_player *player, double distance)
{
	t_surface_ray	ray;

	distance /= TILE_SPAN;
	ray.x = player->pos_x / TILE_SPAN
		+ distance * (player->dir_x - player->plan_x);
	ray.y = player->pos_y / TILE_SPAN
		+ distance * (player->dir_y - player->plan_y);
	ray.step_x = 2 * distance * player->plan_x / WIN_WIDTH;
	ray.step_y = 2 * distance * player->plan_y / WIN_WIDTH;
	return (ray);
}

static inline size_t	tile_coordinate(double position, size_t size)
{
	size_t	texel;

	texel = (size_t)((position - floor(position)) * size);
	if (texel == size)
		return (0);
	return (texel);
}

static void	draw_tile_row(uint8_t *row, const mlx_texture_t *tile,
		t_surface_ray ray, uint32_t fog_color, unsigned int light)
{
	const uint8_t	*pixel;
	unsigned int	fog[3];
	size_t			tx;
	size_t			ty;
	int				x;

	fog[0] = (fog_color >> 24) * (256 - light);
	fog[1] = ((fog_color >> 16) & 255) * (256 - light);
	fog[2] = ((fog_color >> 8) & 255) * (256 - light);
	x = 0;
	while (x++ < WIN_WIDTH)
	{
		tx = tile_coordinate(ray.x, tile->width);
		ty = tile_coordinate(ray.y, tile->height);
		pixel = tile->pixels + (ty * tile->width + tx) * 4;
		row[0] = (uint8_t)((pixel[0] * light + fog[0]) >> 8);
		row[1] = (uint8_t)((pixel[1] * light + fog[1]) >> 8);
		row[2] = (uint8_t)((pixel[2] * light + fog[2]) >> 8);
		row[3] = 255;
		row += 4;
		ray.x += ray.step_x;
		ray.y += ray.step_y;
	}
}

void	draw_surfaces(t_game *game)
{
	mlx_texture_t	*tile;
	uint8_t			*row;
	uint32_t		color;
	double			distance;
	int				y;
	int				horizon;

	horizon = (int)game->player.horizon;
	row = game->img.img->pixels;
	y = -1;
	while (++y < WIN_HEIGHT)
	{
		tile = game->texture.floor_tile;
		color = game->texture.floor;
		if (y < horizon)
		{
			tile = game->texture.ceiling_tile;
			color = game->texture.ceilling;
			if (!tile && game->texture.floor_tile)
				color = sky_color(color, 1.0 - (double)y / horizon);
		}
		distance = (WIN_HEIGHT * 0.5) / fabs(y + 0.5 - horizon);
		if (!tile || distance >= TILES_FADE_DISTANCE)
			fill_row(row, color);
		else
			draw_tile_row(row, tile, plane_ray(&game->player, distance),
				color, (unsigned int)(256 * (1 - distance / TILES_FADE_DISTANCE)));
		row += game->img.img->width * 4;
	}
}
