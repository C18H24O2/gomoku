/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lobby.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jsauvain <jsauvain@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 15:39:23 by jsauvain          #+#    #+#             */
/*   Updated: 2026/12/11 18:42:32 by jsauvain         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#define RAYGUI_IMPLEMENTATION
#include <raygui.h>
#include <raylib.h>
#include "gomoku/lobby.hpp"
#include <iterator>
#include <span>
#include "gomoku/fonts.hpp"

#define COLOR_BACKGROUND		0x16202AFF
#define COLOR_SURFACE			0x1F2B37FF
#define COLOR_BORDER			0x334455FF
#define COLOR_SELECTED			0xE0A458FF
#define COLOR_ON_SELECTED		0x1A1408FF
#define COLOR_TEXT				0xEEF2F5FF
#define COLOR_HOVER				0x2A3846FF
#define COLOR_CONTROL_TEXT		0xD3DCE4FF
#define COLOR_STONE_BLACK		0x0E1013FF
#define COLOR_STONE_EDGE		0x3A4654FF
#define COLOR_TITLE				0xF3EFE6FF
#define COLOR_MUTED				0xA9B6C2FF
#define COLOR_LABEL				0x93A4B4FF
#define COLOR_SELECTED_HOVER	0xF0BE7EFF
#define	COLOR_TRANSPARENT		0x00000000
#define	COLOR_OUTLINE			0x3A4B5CFF
#define TITLE_FONTSIZE			85.0f
#define SUBTITLE_FONTSIZE		(TITLE_FONTSIZE / 3.5f)
#define BUTTON_FONTSIZE			25.0f
#define PLAY_FONTSIZE			(BUTTON_FONTSIZE * 1.5f)
#define OPTIONS_FONTSIZE		30.0f
#define DESCRIPTION_FONTSIZE	(SUBTITLE_FONTSIZE * 0.75f)
#define RADIUS					(TITLE_FONTSIZE / 4.0f)
#define PADDING					5.0f
#define MARGIN					30.0f
#define BUTTON_GAP				5.0f
#define BUTTON_HEIGHT			85.0f
#define COLUMN_GAP				20.0f

template <typename T>
struct Option {
    T        	value;
    const char  *label;
};

struct ButtonStyle {
	unsigned int	border_color_normal;
	unsigned int	base_color_normal;
	unsigned int	text_color_normal;
	unsigned int	border_color_focused;
	unsigned int	base_color_focused;
	unsigned int	text_color_focused;
	unsigned int	border_color_pressed;
	unsigned int	base_color_pressed;
	unsigned int	text_color_pressed;
};

constexpr ButtonStyle play_style = {
	COLOR_SELECTED, COLOR_SELECTED, COLOR_ON_SELECTED,
	COLOR_SELECTED_HOVER, COLOR_SELECTED_HOVER, COLOR_ON_SELECTED,
	COLOR_SELECTED_HOVER, COLOR_TRANSPARENT, COLOR_TEXT
};

constexpr ButtonStyle load_style = {
	COLOR_OUTLINE, COLOR_TRANSPARENT, COLOR_TEXT,
	COLOR_OUTLINE, COLOR_HOVER, COLOR_TEXT,
	COLOR_OUTLINE, COLOR_TRANSPARENT, COLOR_TEXT
};

constexpr ButtonStyle quit_style = load_style;

constexpr Option<Mode> mode_options[] = {
	{Mode::AgainstAI, "Against AI"},
	{Mode::Hotseat, "Hotseat"},
	{Mode::AIAgainstAI, "AI Against AI"},
};

constexpr Option<bool> who_starts_options[] = {
	{true, "Me"},
	{false, "Opponent"}
};

constexpr Option<Difficulty> difficulty_options[] = {
	{Difficulty::Easy, "Easy"},
	{Difficulty::Medium, "Medium"},
	{Difficulty::Hard, "Hard"},
};

constexpr Option<Opening> opening_options[] = {
	{Opening::Standard, "Standard"},
	{Opening::Pro, "Pro"},
	{Opening::Swap, "Swap"},
};


namespace {
	float get_button_width(float column_width, float nb_buttons) {
		return (column_width - BUTTON_GAP * (nb_buttons - 1)) / nb_buttons;
	}

	float draw_text(
		Font font, float font_size,
		const char *description,
		float pos_x, float pos_y,
		Color color
	) {
		DrawTextEx(
			font,
			description,
			Vector2{pos_x, pos_y},
			font_size,
			0.0f,
			color
		);
	
		return font_size;
	}
	
	float draw_title(Fonts fonts, float pos_x, float pos_y) {
		DrawCircleV(
			Vector2{pos_x + RADIUS, pos_y + TITLE_FONTSIZE / 2.0f},
			RADIUS + 1, GetColor(COLOR_STONE_EDGE)
		);
		DrawCircleV(
			Vector2{pos_x + RADIUS, pos_y + TITLE_FONTSIZE / 2.0f},
			RADIUS, GetColor(COLOR_STONE_BLACK)
		);
		DrawCircleV(
			Vector2{pos_x + 2 * RADIUS, pos_y + TITLE_FONTSIZE / 2.0f},
			RADIUS, GetColor(COLOR_TITLE)
		);
		draw_text(
			fonts.title, TITLE_FONTSIZE,
			"Gomoku",
			pos_x + 4 * RADIUS, pos_y,
			GetColor(COLOR_TITLE)
		);
		draw_text(
			fonts.text, SUBTITLE_FONTSIZE,
			"Align five or more stones, or capture ten of your opponent's.",
			pos_x, pos_y + TITLE_FONTSIZE,
			GetColor(COLOR_MUTED)
		);
	
		return TITLE_FONTSIZE + SUBTITLE_FONTSIZE + 2 * PADDING;
	}

	template <typename T>
	float draw_component(
		Font font, const char *component_label,
		std::span<const Option<T>> options, T &component_option,
		float pos_x, float pos_y, float width
	) {
		draw_text(
			font, OPTIONS_FONTSIZE,
			component_label,
			pos_x, pos_y,
			GetColor(COLOR_LABEL)
		);
		
		float nb_buttons = std::size(options);
		float button_width = get_button_width(width, nb_buttons);
		Rectangle bounds = {
			pos_x, pos_y + OPTIONS_FONTSIZE + PADDING,
			button_width, BUTTON_HEIGHT
		};
	
		for (const Option<T> &option : options) {
			bool is_active = component_option == option.value;
			int result = GuiToggle(bounds, option.label, &is_active);
			if (result == RESULT_CHANGED) {
				component_option = option.value;
			}
			bounds.x += button_width + BUTTON_GAP;
		}
		
		return OPTIONS_FONTSIZE + PADDING + bounds.height;
	}

	float draw_opening(
		Font font, const std::string &opening_list, Opening &selected_opening,
		bool &opening_edit, float pos_x, float pos_y, float width
	) {
		draw_text(
			font, OPTIONS_FONTSIZE,
			"OPENING",
			pos_x, pos_y,
			GetColor(COLOR_LABEL)
		);

		Rectangle bounds = {
			pos_x, pos_y + OPTIONS_FONTSIZE + PADDING,
			width, BUTTON_HEIGHT
		};
		int is_active = 0;
		for (const Option<Opening> &option : opening_options) {
			if (option.value == selected_opening){
				break;
			}
			is_active++;
		}
		int result = GuiDropdownBox(bounds, opening_list.c_str(), &is_active, opening_edit);
		if (result) {
			opening_edit = !opening_edit;
		}
		selected_opening = opening_options[is_active].value;

		return OPTIONS_FONTSIZE + PADDING + bounds.height;
	}

	void apply_button_style(const ButtonStyle &style) {
		GuiSetStyle(BUTTON, BORDER_COLOR_NORMAL, style.border_color_normal);
		GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, style.base_color_normal);
		GuiSetStyle(BUTTON, TEXT_COLOR_NORMAL, style.text_color_normal);
		GuiSetStyle(BUTTON, BORDER_COLOR_FOCUSED, style.border_color_focused);
		GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, style.base_color_focused);
		GuiSetStyle(BUTTON, TEXT_COLOR_FOCUSED, style.text_color_focused);
		GuiSetStyle(BUTTON, BASE_COLOR_PRESSED, style.base_color_pressed);
		GuiSetStyle(BUTTON, BORDER_COLOR_PRESSED, style.border_color_pressed);
		GuiSetStyle(BUTTON, TEXT_COLOR_PRESSED, style.text_color_pressed);
	}

	void draw_play_and_quit_buttons(Fonts fonts, float pos_x, float pos_y, float width) {
		float button_width = get_button_width(width, 2);
		
		// Play
		Rectangle bounds = {
			pos_x, pos_y + OPTIONS_FONTSIZE + PADDING,
			button_width * 0.4f, BUTTON_HEIGHT
		};
		GuiSetFont(fonts.title);
		GuiSetStyle(DEFAULT, TEXT_SIZE, PLAY_FONTSIZE);
		apply_button_style(play_style);
		GuiButton(bounds, "Play");
		
		// Load a game
		bounds.x += button_width * 0.4f + BUTTON_GAP;
		bounds.width = button_width * 0.4f;
		GuiSetFont(fonts.ui);
		GuiSetStyle(DEFAULT, TEXT_SIZE, BUTTON_FONTSIZE);
		apply_button_style(load_style);
		GuiButton(bounds, "Load a game");

		// Quit
		bounds.width = button_width * 0.3f;
		bounds.x = pos_x + width - button_width * 0.3f;
		apply_button_style(quit_style);
		GuiButton(bounds, "Quit");
	}
}

Lobby::Lobby(const Fonts &fonts) {
	GuiSetStyle(DEFAULT, BACKGROUND_COLOR, COLOR_SURFACE);
	GuiSetStyle(DEFAULT, LINE_COLOR, COLOR_BORDER);
	GuiSetStyle(DEFAULT, TEXT_SIZE, BUTTON_FONTSIZE);
	GuiSetStyle(DEFAULT, BASE_COLOR_NORMAL, COLOR_SURFACE);
	GuiSetStyle(DEFAULT, BORDER_COLOR_NORMAL, COLOR_BORDER);
	GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, COLOR_CONTROL_TEXT);
	GuiSetStyle(DEFAULT, BASE_COLOR_FOCUSED, COLOR_HOVER);
	GuiSetStyle(DEFAULT, BORDER_COLOR_FOCUSED, COLOR_BORDER);
	GuiSetStyle(DEFAULT, TEXT_COLOR_FOCUSED, COLOR_TEXT);
	GuiSetStyle(DEFAULT, BASE_COLOR_PRESSED, COLOR_SELECTED);
	GuiSetStyle(DEFAULT, BORDER_COLOR_PRESSED, COLOR_SELECTED);
	GuiSetStyle(DEFAULT, TEXT_COLOR_PRESSED, COLOR_ON_SELECTED);
	GuiSetStyle(DROPDOWNBOX, TEXT_COLOR_NORMAL, COLOR_TEXT);
	GuiSetStyle(DROPDOWNBOX, DROPDOWN_ARROW_HIDDEN, 1);

	for (const Option<Opening> &opening : opening_options) {
		if (!this->opening_list.empty()) {
			this->opening_list += ";";
		}
		this->opening_list += opening.label;
	}

	this->fonts = fonts;
	GuiSetFont(fonts.ui);
}

void Lobby::update_and_draw(void) {
	ClearBackground(GetColor(COLOR_BACKGROUND));

	float screen_width = static_cast<float>(GetScreenWidth());
	float lobby_pos_x = screen_width * 0.04f;
	float lobby_pos_y = static_cast<float>(GetScreenHeight()) * 0.15f;
	float content_width = (screen_width - lobby_pos_x * 2.0f) / 2.0f;
	
	// Title
	float pos_y = draw_title(this->fonts, lobby_pos_x, lobby_pos_y) + lobby_pos_y + MARGIN;

	// Mode
	pos_y += draw_component<Mode>(
		this->fonts.ui,
		"MODE", mode_options, this->mode,
		lobby_pos_x, pos_y, content_width
	) + MARGIN;

	// Who Starts ?
	// Difficulty
	float difficulty_pos_x = lobby_pos_x;
	float column_width = content_width / 2.0f - COLUMN_GAP / 2.0f;
	switch (this->mode) {
		case Mode::AgainstAI:
			difficulty_pos_x += column_width + COLUMN_GAP;
			draw_component<bool>(
				this->fonts.ui,
				"WHO STARTS ?", who_starts_options, this->user_start,
				lobby_pos_x, pos_y, column_width
			);
			pos_y += draw_component<Difficulty>(
				this->fonts.ui,
				"DIFFICULTY", difficulty_options, this->difficulty,
				difficulty_pos_x, pos_y, column_width
			);
			break;

		case Mode::Hotseat:
			pos_y += draw_component<bool>(
				this->fonts.ui,
				"WHO STARTS ?", who_starts_options, this->user_start,
				lobby_pos_x, pos_y, content_width
			);
			break;

		case Mode::AIAgainstAI:
			pos_y += draw_component<Difficulty>(
				this->fonts.ui,
				"DIFFICULTY", difficulty_options, this->difficulty,
				difficulty_pos_x, pos_y, content_width
			);
			break;
	}
	const char *description = (this->selected_opening == Opening::Swap)
			? "The starting player places the first 3 stones."
			: "The starting player plays black.";
	pos_y += draw_text(
		this->fonts.text, DESCRIPTION_FONTSIZE,
		description,
		lobby_pos_x, pos_y + 2 * PADDING,
		GetColor(COLOR_MUTED)
	) + 2 * PADDING + MARGIN;

	// Opening
	pos_y += draw_opening(
		this->fonts.ui, this->opening_list,
		this->selected_opening, this->opening_edit,
		lobby_pos_x, pos_y, content_width
	);
	if (!this->opening_edit) {
		std::string opening_description;
		if (this->selected_opening == Opening::Standard) {
			opening_description = "No restrictions. Black moves first and can play anywhere.";
		} else if (this->selected_opening == Opening::Pro) {
			opening_description = "Black opens at the center. Its second stone must be 3+ points away.";
		} else if (this->selected_opening == Opening::Swap) {
			opening_description = "One player places 2 black stones and 1 white. The other picks a color.";
		}
		draw_text(
			this->fonts.text, DESCRIPTION_FONTSIZE,
			opening_description.c_str(),
			lobby_pos_x, pos_y + 2 * PADDING,
			GetColor(COLOR_MUTED)
		);
	}

	// Start game or quit buttons
	if (!this->opening_edit) {
		draw_play_and_quit_buttons(this->fonts, lobby_pos_x, pos_y + 2 * MARGIN, content_width);
	}

	// Draw gomoku board
}
