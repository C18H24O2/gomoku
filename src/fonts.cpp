/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fonts.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jsauvain <jsauvain@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:27:17 by jsauvain          #+#    #+#             */
/*   Updated: 2026/12/11 18:34:01 by jsauvain         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gomoku/fonts.hpp"
#include <print>

Fonts load_fonts(void) {
    Fonts fonts;
    
    fonts.title = LoadFontEx(
        "./assets/fonts/SpaceGrotesk/SpaceGrotesk-Bold.ttf",
        85, nullptr, 0
    );
    if (!IsFontValid(fonts.title)) {
        std::println(stderr, "Could not load font SpaceGrotesk-Bold, using default font.");
        fonts.title = GetFontDefault();
    } else {
        SetTextureFilter(fonts.title.texture, TEXTURE_FILTER_BILINEAR);
    }
    fonts.text = LoadFontEx(
        "./assets/fonts/Inter/Inter_18pt-Regular.ttf",
        30, nullptr, 0
    );
    if (!IsFontValid(fonts.text)) {
        std::println(stderr, "Could not load font Inter_18pt-Regular, using default font.");
        fonts.text = GetFontDefault();
    } else {
        SetTextureFilter(fonts.text.texture, TEXTURE_FILTER_BILINEAR);
    }
    fonts.ui = LoadFontEx(
        "./assets/fonts/Inter/Inter_18pt-SemiBold.ttf",
        30, nullptr, 0
    );
    if (!IsFontValid(fonts.ui)) {
        std::println(stderr, "Could not load font Inter_18pt-SemiBold, using default font.");
        fonts.ui = GetFontDefault();
    } else {
        SetTextureFilter(fonts.ui.texture, TEXTURE_FILTER_BILINEAR);
    }

    return fonts;
}

void unload_fonts(const Fonts &fonts) {
    UnloadFont(fonts.title);
    UnloadFont(fonts.text);
    UnloadFont(fonts.ui);
}
