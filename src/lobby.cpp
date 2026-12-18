/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lobby.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jsauvain <jsauvain@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 15:39:23 by jsauvain          #+#    #+#             */
/*   Updated: 2026/12/18 02:38:21 by jsauvain         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#define RAYGUI_IMPLEMENTATION
#include <raygui.h>
#include <raylib.h>
#include <iterator>
#include <span>
#include <algorithm>
#include "gomoku/lobby.hpp"
#include "gomoku/fonts.hpp"

#define DESIGN_WIDTH			1920.0f
#define DESIGN_HEIGHT			1080.0f
#define LEFT_MARGIN				77.0f
#define TOP_MARGIN				162.0f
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

namespace {
	struct ButtonStyle {
		// Normal
		unsigned int	border_color_normal;
		unsigned int	base_color_normal;
		unsigned int	text_color_normal;
	
		// Focused
		unsigned int	border_color_focused;
		unsigned int	base_color_focused;
		unsigned int	text_color_focused;
	
		// Pressed
		unsigned int	border_color_pressed;
		unsigned int	base_color_pressed;
		unsigned int	text_color_pressed;
	};
	
	constexpr ButtonStyle play_style = {
		// Normal
		COLOR_SELECTED, COLOR_SELECTED, COLOR_ON_SELECTED,
		// Focused
		COLOR_SELECTED_HOVER, COLOR_SELECTED_HOVER, COLOR_ON_SELECTED,
		// Pressed
		COLOR_SELECTED_HOVER, COLOR_TRANSPARENT, COLOR_TEXT
	};
	
	constexpr ButtonStyle load_style = {
		// Normal
		COLOR_OUTLINE, COLOR_TRANSPARENT, COLOR_TEXT,
		// Focused
		COLOR_OUTLINE, COLOR_HOVER, COLOR_TEXT,
		// Pressed
		COLOR_OUTLINE, COLOR_TRANSPARENT, COLOR_TEXT
	};
	
	constexpr ButtonStyle quit_style = load_style;
	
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
	
	struct OpeningOption {
		Opening		opening;
		const char	*name;
		const char	*description;
		const char	*starter_hint;
	};
	
	constexpr OpeningOption opening_options[] = {
		{
			Opening::Standard,
			"Standard",
			"No restrictions. Black moves first and can play anywhere.",
			"The starting player plays black."
		},
		{
			Opening::Pro,
			"Pro",
			"Black opens at the center. Its second stone must be 3+ points away.",
			"The starting player plays black."
		},
		{
			Opening::Swap,
			"Swap",
			"One player places 2 black stones and 1 white. The other picks a color.",
			"The starting player places the first 3 stones."
		},
	};

	struct Layout {
		float	scale;

		// Positions
		float	lobby_pos_x;
		float	lobby_pos_y;
		float	content_width;

		// Spacing
		float	padding;
		float	margin;
		float	button_gap;
		float	column_gap;

		// Sizes
		float	button_height;
		float	radius;

		// Font sizes
		float	title_fontsize;
		float	subtitle_fontsize;
		float	options_fontsize;
		float	description_fontsize;
		float	button_fontsize;
		float	play_fontsize;
	};

	float get_button_width(float column_width, float nb_buttons, float button_gap) {
		return (column_width - button_gap * (nb_buttons - 1)) / nb_buttons;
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
	
	float draw_title(const Fonts &fonts, float pos_x, float pos_y, const Layout &layout) {
		DrawCircleV(
			Vector2{pos_x + layout.radius, pos_y + layout.title_fontsize / 2.0f},
			layout.radius + 1, GetColor(COLOR_STONE_EDGE)
		);
		DrawCircleV(
			Vector2{pos_x + layout.radius, pos_y + layout.title_fontsize / 2.0f},
			layout.radius, GetColor(COLOR_STONE_BLACK)
		);
		DrawCircleV(
			Vector2{pos_x + 2 * layout.radius, pos_y + layout.title_fontsize / 2.0f},
			layout.radius, GetColor(COLOR_TITLE)
		);
		draw_text(
			fonts.title, layout.title_fontsize,
			"Gomoku",
			pos_x + 4 * layout.radius, pos_y,
			GetColor(COLOR_TITLE)
		);
		draw_text(
			fonts.text, layout.subtitle_fontsize,
			"Align five or more stones, or capture ten of your opponent's.",
			pos_x, pos_y + layout.title_fontsize,
			GetColor(COLOR_MUTED)
		);

		return layout.title_fontsize + layout.subtitle_fontsize + 2 * layout.padding;
	}

	template <typename T>
	float draw_component(
		Font font, const char *component_label,
		std::span<const Option<T>> options, T &component_option,
		float pos_x, float pos_y, float width, const Layout &layout
	) {
		draw_text(
			font, layout.options_fontsize,
			component_label,
			pos_x, pos_y,
			GetColor(COLOR_LABEL)
		);

		float nb_buttons = std::size(options);
		float button_width = get_button_width(width, nb_buttons, layout.button_gap);
		Rectangle bounds = {
			pos_x, pos_y + layout.options_fontsize + layout.padding,
			button_width, layout.button_height
		};

		for (const Option<T> &option : options) {
			bool is_active = component_option == option.value;
			int result = GuiToggle(bounds, option.label, &is_active);
			if (result == RESULT_CHANGED) {
				component_option = option.value;
			}
			bounds.x += button_width + layout.button_gap;
		}

		return layout.options_fontsize + layout.padding + bounds.height;
	}

	int get_opening_index(Opening selected_opening) {
		int idx = 0;
		for (const OpeningOption &option : opening_options) {
			if (option.opening == selected_opening){
				return idx;
			}
			idx++;
		}
		return 0;
	}

	float draw_opening(
		Font font, const std::string &opening_list, Opening &selected_opening,
		bool &opening_edit, float pos_x, float pos_y, float width, const Layout &layout
	) {
		draw_text(
			font, layout.options_fontsize,
			"OPENING",
			pos_x, pos_y,
			GetColor(COLOR_LABEL)
		);

		Rectangle bounds = {
			pos_x, pos_y + layout.options_fontsize + layout.padding,
			width, layout.button_height
		};
		int opening_idx = get_opening_index(selected_opening);
		int result = GuiDropdownBox(bounds, opening_list.c_str(), &opening_idx, opening_edit);
		if (result) {
			opening_edit = !opening_edit;
		}
		selected_opening = opening_options[opening_idx].opening;

		return layout.options_fontsize + layout.padding + bounds.height;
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

	void draw_play_and_quit_buttons(
		const Fonts &fonts, float pos_x, float pos_y,
		float width, const Layout &layout
	) {
		const float button_width = get_button_width(width, 2, layout.button_gap);
		// Play
		Rectangle bounds = {
			pos_x, pos_y + layout.options_fontsize + layout.padding,
			button_width * 0.4f, layout.button_height
		};
		GuiSetFont(fonts.title);
		GuiSetStyle(DEFAULT, TEXT_SIZE, static_cast<int>(layout.play_fontsize));
		apply_button_style(play_style);
		GuiButton(bounds, "Play");

		// Load a game
		bounds.x += button_width * 0.4f + layout.button_gap;
		bounds.width = button_width * 0.4f;
		GuiSetFont(fonts.ui);
		GuiSetStyle(DEFAULT, TEXT_SIZE, static_cast<int>(layout.button_fontsize));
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

	for (const OpeningOption &opening : opening_options) {
		if (!this->opening_list.empty()) {
			this->opening_list += ";";
		}
		this->opening_list += opening.name;
	}

	this->fonts = fonts;
	GuiSetFont(fonts.ui);
}

void Lobby::update_and_draw(void) {
	ClearBackground(GetColor(COLOR_BACKGROUND));

	float screen_width = static_cast<float>(GetScreenWidth());
	float screen_height = static_cast<float>(GetScreenHeight());
	float scale = std::min(screen_width / DESIGN_WIDTH, screen_height / DESIGN_HEIGHT);
	float origin_x = (screen_width - DESIGN_WIDTH * scale) / 2;
	float origin_y = (screen_height - DESIGN_HEIGHT * scale) / 2;
	const Layout layout = {
		.scale = scale,
		.lobby_pos_x = origin_x + LEFT_MARGIN * scale,
		.lobby_pos_y = origin_y + TOP_MARGIN * scale,
		.content_width = ((DESIGN_WIDTH - LEFT_MARGIN * 2.0f) / 2.0f) * scale,
		.padding = PADDING * scale,
		.margin = MARGIN * scale,
		.button_gap = BUTTON_GAP * scale,
		.column_gap = COLUMN_GAP * scale,
		.button_height = BUTTON_HEIGHT * scale,
		.radius = RADIUS * scale,
		.title_fontsize = TITLE_FONTSIZE * scale,
		.subtitle_fontsize = SUBTITLE_FONTSIZE * scale,
		.options_fontsize = OPTIONS_FONTSIZE * scale,
		.description_fontsize = DESCRIPTION_FONTSIZE * scale,
		.button_fontsize = BUTTON_FONTSIZE * scale,
		.play_fontsize = PLAY_FONTSIZE * scale,
	};

	GuiSetStyle(DEFAULT, TEXT_SIZE, static_cast<int>(layout.button_fontsize));

	// Title
	float pos_y = draw_title(
		this->fonts, layout.lobby_pos_x, layout.lobby_pos_y, layout
	) + layout.lobby_pos_y + layout.margin;

	// Mode
	pos_y += draw_component<Mode>(
		this->fonts.ui,
		"MODE", mode_options, this->mode,
		layout.lobby_pos_x, pos_y, layout.content_width, layout
	) + layout.margin;

	// Who Starts + Difficulty
	bool show_who_starts = this->mode != Mode::AIAgainstAI;
	bool show_difficulty = this->mode != Mode::Hotseat;
	bool show_both = show_who_starts && show_difficulty;

	float column_width = layout.content_width / 2.0f - layout.column_gap / 2.0f;
	float component_width = show_both ? column_width : layout.content_width;
	float difficulty_pos_x = show_both
		? layout.lobby_pos_x + column_width + layout.column_gap
		: layout.lobby_pos_x;
	float row_height = 0.0f;
	if (show_who_starts) {
		row_height = draw_component<bool>(
			this->fonts.ui,
			"WHO STARTS ?", who_starts_options, this->user_start,
			layout.lobby_pos_x, pos_y, component_width, layout
		);
	}
	if (show_difficulty) {
		row_height = draw_component<Difficulty>(
			this->fonts.ui,
			"DIFFICULTY", difficulty_options, this->difficulty,
			difficulty_pos_x, pos_y, component_width, layout
		);
	}
	pos_y += row_height;
	int opening_idx = get_opening_index(this->selected_opening);
	pos_y += draw_text(
		this->fonts.text, layout.description_fontsize,
		opening_options[opening_idx].starter_hint,
		layout.lobby_pos_x,
		pos_y + 2 * layout.padding,
		GetColor(COLOR_MUTED)
	) + 2 * layout.padding + layout.margin;

	// Opening
	pos_y += draw_opening(
		this->fonts.ui, this->opening_list,
		this->selected_opening, this->opening_edit,
		layout.lobby_pos_x, pos_y, layout.content_width, layout
	);
	if (!this->opening_edit) {
		opening_idx = get_opening_index(this->selected_opening);
		draw_text(
			this->fonts.text,
			layout.description_fontsize,
			opening_options[opening_idx].description,
			layout.lobby_pos_x,
			pos_y + 2 * layout.padding,
			GetColor(COLOR_MUTED)
		);
	}

	// Start game or quit buttons
	if (!this->opening_edit) {
		draw_play_and_quit_buttons(
			this->fonts,
			layout.lobby_pos_x,
			pos_y + 2 * layout.margin,
			layout.content_width,
			layout
		);
	}

	// Draw gomoku board
}
