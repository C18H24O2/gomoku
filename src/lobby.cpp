/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lobby.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jsauvain <jsauvain@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 15:39:23 by jsauvain          #+#    #+#             */
/*   Updated: 2026/12/09 18:49:46 by jsauvain         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#define RAYGUI_IMPLEMENTATION
#include <raygui.h>
#include <raylib.h>
#include "gomoku/lobby.hpp"

#define COLOR_BACKGROUND	0x222E3AFF
#define	TOGGLE_BG_PRESSED	0xB8A64FFF
#define	TOGGLE_BG_HOVER		0x3A4450FF
#define TOGGLE_TEXT_HOVER	0x10161CFF
#define TITLE_FONTSIZE		85
#define BUTTON_FONTSIZE		25
#define MODE_FONTSIZE		30
#define RADIUS				(TITLE_FONTSIZE / 4)


struct ModeOption {
    Mode        mode;
    const char  *label;
};

constexpr ModeOption	mode_options[] = {
	{Mode::AgainstAI, "Against AI"},
	{Mode::Hotseat, "Hotseat"},
	{Mode::AIAgainstAI, "AI Against AI"},
};


Lobby::Lobby(void) {
	GuiSetStyle(DEFAULT, TEXT_SIZE, BUTTON_FONTSIZE);
	GuiSetStyle(TOGGLE, BASE_COLOR_FOCUSED, TOGGLE_BG_HOVER);
	GuiSetStyle(TOGGLE, BASE_COLOR_PRESSED, TOGGLE_BG_PRESSED);
	GuiSetStyle(TOGGLE, TEXT_COLOR_FOCUSED, TOGGLE_TEXT_HOVER);
	GuiSetStyle(TOGGLE, TEXT_COLOR_PRESSED, TOGGLE_TEXT_HOVER);
}

void Lobby::update_and_draw(void) {
	ClearBackground(GetColor(COLOR_BACKGROUND));

	float screen_width = static_cast<float>(GetScreenWidth());
	float lobby_pos_x = screen_width * 0.07f;
	float title_pos_y = static_cast<float>(GetScreenHeight()) * 0.15f;

	this->draw_title(lobby_pos_x, title_pos_y);
	this->draw_mode(lobby_pos_x, title_pos_y, screen_width);
}
void Lobby::draw_title(float lobby_pos_x, float title_pos_y) {
	DrawCircleV(
		Vector2{lobby_pos_x + RADIUS, title_pos_y},
		RADIUS, BLACK
	);
	DrawCircleV(
		Vector2{lobby_pos_x + 2 * RADIUS, title_pos_y},
		RADIUS, WHITE
	);
	DrawTextEx(
		GetFontDefault(),
		"Gomoku",
		Vector2{lobby_pos_x + 4 * RADIUS, title_pos_y - TITLE_FONTSIZE / 2.0f},
		TITLE_FONTSIZE,
		TITLE_FONTSIZE / 10,
		WHITE
	);
}

void Lobby::draw_mode(float lobby_pos_x, float title_pos_y, float screen_width) {
	float mode_pos_y = title_pos_y * 1.75f;
	DrawTextEx(
		GetFontDefault(),
		"MODE",
		Vector2{lobby_pos_x, mode_pos_y - MODE_FONTSIZE / 2},
		MODE_FONTSIZE,
		MODE_FONTSIZE / 10,
		GRAY
	);
	
	float button_gap = 5.0f;
	float button_width = screen_width / 7.0f;
	Rectangle bounds = {
		lobby_pos_x, mode_pos_y + 25.0f,
		button_width, TITLE_FONTSIZE
	};

	for (const ModeOption &mode_option : mode_options) {
		bool is_active = this->mode == mode_option.mode;
		int result = GuiToggle(bounds, mode_option.label, &is_active);
		if (result == RESULT_CHANGED) {
			this->mode = mode_option.mode;
		}
		bounds.x += button_width + button_gap;
	}
}