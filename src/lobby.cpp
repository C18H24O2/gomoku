/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lobby.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jsauvain <jsauvain@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 15:39:23 by jsauvain          #+#    #+#             */
/*   Updated: 2026/12/10 18:32:39 by jsauvain         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#define RAYGUI_IMPLEMENTATION
#include <raygui.h>
#include <raylib.h>
#include "gomoku/lobby.hpp"
#include <iterator>
#include <span>

#define COLOR_BACKGROUND		0x222E3AFF
#define	TOGGLE_BG_PRESSED		0xB8A64FFF
#define	TOGGLE_BG_HOVER			0x3A4450FF
#define TOGGLE_TEXT_HOVER		0x10161CFF
#define TITLE_FONTSIZE			85.0f
#define SUBTITLE_FONTSIZE		(TITLE_FONTSIZE / 3.5f)
#define BUTTON_FONTSIZE			25.0f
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

	float draw_text(const char *description, float pos_x, float pos_y, float font_size, Color color) {
		DrawTextEx(
			GetFontDefault(),
			description,
			Vector2{pos_x, pos_y},
			font_size,
			font_size / 10,
			color
		);
	
		return font_size;
	}
	
	float draw_title(float pos_x, float pos_y) {
		DrawCircleV(
			Vector2{pos_x + RADIUS, pos_y + TITLE_FONTSIZE / 2.0f},
			RADIUS, BLACK
		);
		DrawCircleV(
			Vector2{pos_x + 2 * RADIUS, pos_y + TITLE_FONTSIZE / 2.0f},
			RADIUS, WHITE
		);
		draw_text(
			"Gomoku",
			pos_x + 4 * RADIUS, pos_y,
			TITLE_FONTSIZE, WHITE
		);
		draw_text(
			"Align five or more stones, or capture ten of your opponent's.",
			pos_x, pos_y + TITLE_FONTSIZE,
			SUBTITLE_FONTSIZE, GRAY
		);
	
		return TITLE_FONTSIZE + SUBTITLE_FONTSIZE + 2 * PADDING;
	}

	template <typename T>
	float draw_component(
		const char *component_label, std::span<const Option<T>> options,
		T &component_option, float pos_x, float pos_y, float width
	) {
		draw_text(
			component_label,
			pos_x, pos_y,
			OPTIONS_FONTSIZE, GRAY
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
		const std::string &opening_list, Opening &selected_opening,
		bool &opening_edit, float pos_x, float pos_y, float width
	) {
		draw_text(
			"OPENING",
			pos_x, pos_y,
			OPTIONS_FONTSIZE, GRAY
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

	void draw_play_and_quit_buttons(float pos_x, float pos_y, float width) {
		float button_width = get_button_width(width, 2);
		
		// Play
		Rectangle bounds = {
			pos_x, pos_y + OPTIONS_FONTSIZE + PADDING,
			button_width * 0.3f, BUTTON_HEIGHT
		};
		GuiButton(bounds, "Play");
		
		// Load a game
		bounds.x += button_width * 0.3f + BUTTON_GAP;
		bounds.width = button_width * 0.4f;
		GuiButton(bounds, "Load a game");

		// Quit
		bounds.x = pos_x + width - button_width * 0.3f;
		bounds.width = button_width * 0.3f;
		GuiButton(bounds, "Quit");
	}
}

Lobby::Lobby(void) {
	GuiSetStyle(DEFAULT, TEXT_SIZE, BUTTON_FONTSIZE);
	GuiSetStyle(TOGGLE, BASE_COLOR_FOCUSED, TOGGLE_BG_HOVER);
	GuiSetStyle(TOGGLE, BASE_COLOR_PRESSED, TOGGLE_BG_PRESSED);
	GuiSetStyle(TOGGLE, TEXT_COLOR_FOCUSED, TOGGLE_TEXT_HOVER);
	GuiSetStyle(TOGGLE, TEXT_COLOR_PRESSED, TOGGLE_TEXT_HOVER);
	GuiSetStyle(DROPDOWNBOX, BASE_COLOR_FOCUSED, TOGGLE_BG_HOVER);
	GuiSetStyle(DROPDOWNBOX, BASE_COLOR_PRESSED, TOGGLE_BG_PRESSED);
	GuiSetStyle(DROPDOWNBOX, TEXT_COLOR_FOCUSED, TOGGLE_TEXT_HOVER);
	GuiSetStyle(DROPDOWNBOX, TEXT_COLOR_PRESSED, TOGGLE_TEXT_HOVER);
	GuiSetStyle(DROPDOWNBOX, DROPDOWN_ARROW_HIDDEN, 1);

	for (const Option<Opening> &opening : opening_options) {
		if (!this->opening_list.empty()) {
			this->opening_list += ";";
		}
		this->opening_list += opening.label;
	}
}

void Lobby::update_and_draw(void) {
	ClearBackground(GetColor(COLOR_BACKGROUND));

	float screen_width = static_cast<float>(GetScreenWidth());
	float lobby_pos_x = screen_width * 0.04f;
	float lobby_pos_y = static_cast<float>(GetScreenHeight()) * 0.15f;
	float content_width = (screen_width - lobby_pos_x * 2.0f) / 2.0f;
	
	// Title
	float pos_y = draw_title(lobby_pos_x, lobby_pos_y) + lobby_pos_y + MARGIN;

	// Mode
	pos_y += draw_component<Mode>(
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
				"WHO STARTS ?", who_starts_options, this->user_start,
				lobby_pos_x, pos_y, column_width
			);
			pos_y += draw_component<Difficulty>(
				"DIFFICULTY", difficulty_options, this->difficulty,
				difficulty_pos_x, pos_y, column_width
			);
			break;

		case Mode::Hotseat:
			pos_y += draw_component<bool>(
				"WHO STARTS ?", who_starts_options, this->user_start,
				lobby_pos_x, pos_y, content_width
			);
			break;

		case Mode::AIAgainstAI:
			pos_y += draw_component<Difficulty>(
				"DIFFICULTY", difficulty_options, this->difficulty,
				difficulty_pos_x, pos_y, content_width
			);
			break;
	}
	pos_y += draw_text(
		"The starting player plays black.",
		lobby_pos_x, pos_y + 2 * PADDING,
		DESCRIPTION_FONTSIZE, GRAY
	) + 2 * PADDING + MARGIN;

	// Opening
	pos_y += draw_opening(
		this->opening_list, this->selected_opening, this->opening_edit,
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
			opening_description.c_str(),
			lobby_pos_x, pos_y + 2 * PADDING,
			DESCRIPTION_FONTSIZE, GRAY
		);
	}

	// Start game or quit buttons
	if (!this->opening_edit) {
		draw_play_and_quit_buttons(lobby_pos_x, pos_y + 2 * MARGIN, content_width);
	}
}