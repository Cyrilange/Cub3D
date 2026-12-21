#include "combat.h"

#define HUD_GLYPH_WIDTH 10
#define HUD_INK 0x111921FF
#define HUD_ACCENT 0x70DBD3FF
#define HUD_DANGER 0xFF6950FF

static void	fill(t_game *game, t_sprite rect, uint32_t color)
{
	int	x;
	int	y;

	y = rect.top;
	while (y < rect.top + rect.height)
	{
		x = rect.left;
		while (x < rect.left + rect.width)
			ft_put_pixel(game, x++, y, color);
		y++;
	}
}

static void	draw_text(t_game *game, int x, int y, const char *text)
{
	const mlx_texture_t	*font;
	int					offset;
	uint32_t			row;
	int					column;

	font = mlx_get_font();
	while (*text)
	{
		offset = mlx_get_texoffset(*text++);
		row = 0;
		while (row < font->height)
		{
			column = 0;
			while (column < HUD_GLYPH_WIDTH)
			{
				put_sprite_pixel(game, x + column, y + row,
					&font->pixels[(row * font->width + offset + column) * 4]);
				column++;
			}
			row++;
		}
		x += HUD_GLYPH_WIDTH;
	}
}

static void	draw_flash(t_game *game, int x, int y)
{
	int	i;

	i = 0;
	while (i < 25)
	{
		fill(game, (t_sprite){x - i, y + i, 2 * i + 1, 1}, 0xF47926FF);
		fill(game, (t_sprite){x - i / 2, y + 9 + i, i + 1, 1}, 0xFFE388FF);
		i++;
	}
	fill(game, (t_sprite){x - 3, y + 15, 7, 23}, 0xFFFFDBFF);
	fill(game, (t_sprite){x - 20, y + 28, 41, 3}, 0xFFD05EFF);
}

static void	draw_weapon(t_game *game, double now)
{
	t_combat	*combat;
	t_sprite	weapon;
	double		recoil;
	double		reload;

	combat = &game->combat;
	weapon.width = 352;
	weapon.height = weapon.width * combat->weapon->height
		/ combat->weapon->width;
	recoil = fmax(0, combat->fire_at - now) / SHOT_INTERVAL;
	reload = 0;
	if (combat->reload_at)
		reload = sin(fmax(0, combat->reload_at - now)
				/ RELOAD_DURATION * 3.141592653589793);
	weapon.left = (WIN_WIDTH - weapon.width) / 2 + (int)(recoil * 5);
	weapon.top = WIN_HEIGHT - weapon.height + (int)(recoil * 18 + reload * 105);
	draw_sprite(game, combat->weapon, weapon);
	if (now < combat->flash_until)
		draw_flash(game, weapon.left + weapon.width / 2, weapon.top - 27);
}

static void	draw_crosshair(t_game *game, double now)
{
	uint32_t	color;
	int			x;
	int			y;

	x = WIN_WIDTH / 2;
	y = WIN_HEIGHT / 2;
	color = WHITE;
	if (now < game->combat.hit_until)
		color = HUD_DANGER;
	fill(game, (t_sprite){x - 12, y - 1, 25, 3}, HUD_INK);
	fill(game, (t_sprite){x - 1, y - 12, 3, 25}, HUD_INK);
	fill(game, (t_sprite){x - 10, y, 7, 1}, color);
	fill(game, (t_sprite){x + 4, y, 7, 1}, color);
	fill(game, (t_sprite){x, y - 10, 1, 7}, color);
	fill(game, (t_sprite){x, y + 4, 1, 7}, color);
	ft_put_pixel(game, x, y, color);
}

static void	draw_status(t_game *game)
{
	t_combat	*combat;
	char		label[64];

	combat = &game->combat;
	fill(game, (t_sprite){24, WIN_HEIGHT - 65, 144, 43}, HUD_INK);
	snprintf(label, sizeof(label), "PV %d", combat->health);
	draw_text(game, 34, WIN_HEIGHT - 64, label);
	fill(game, (t_sprite){34, WIN_HEIGHT - 40, 124, 6}, 0x3C4B56FF);
	fill(game, (t_sprite){34, WIN_HEIGHT - 40,
		124 * combat->health / PLAYER_HEALTH, 6}, HUD_ACCENT);
	fill(game, (t_sprite){WIN_WIDTH - 222, WIN_HEIGHT - 65, 198, 43}, HUD_INK);
	snprintf(label, sizeof(label), "MUNITIONS  %02d/%02d",
		combat->ammo, MAGAZINE_SIZE);
	if (combat->reload_at)
		snprintf(label, sizeof(label), "RECHARGEMENT...");
	draw_text(game, WIN_WIDTH - 211, WIN_HEIGHT - 54, label);
	if (combat->count)
	{
		fill(game, (t_sprite){24, 24, 198, 32}, HUD_INK);
		snprintf(label, sizeof(label), "DRONES  %zu", combat->remaining);
		draw_text(game, 34, 30, label);
	}
}

static void	draw_result(t_game *game)
{
	int			x;
	int			y;
	const char	*title;

	x = (WIN_WIDTH - 344) / 2;
	y = (WIN_HEIGHT - 96) / 2;
	title = "MISSION ACCOMPLIE";
	if (!game->combat.health)
		title = "PARTIE PERDUE";
	fill(game, (t_sprite){x, y, 344, 96}, HUD_INK);
	fill(game, (t_sprite){x, y, 344, 3}, HUD_ACCENT);
	draw_text(game, (WIN_WIDTH - (int)strlen(title) * HUD_GLYPH_WIDTH) / 2,
		y + 21, title);
	draw_text(game, (WIN_WIDTH - 190) / 2, y + 53, "ENTREE POUR REJOUER");
}

void	draw_combat_hud(t_game *game, double now)
{
	draw_weapon(game, now);
	if (now + 0.48 < game->combat.hurt_until)
	{
		fill(game, (t_sprite){0, 0, 6, WIN_HEIGHT}, HUD_DANGER);
		fill(game, (t_sprite){WIN_WIDTH - 6, 0, 6, WIN_HEIGHT}, HUD_DANGER);
	}
	draw_status(game);
	if (combat_finished(&game->combat))
		draw_result(game);
	else
		draw_crosshair(game, now);
}
