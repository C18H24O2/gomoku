/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lobby.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jsauvain <jsauvain@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 15:45:50 by jsauvain          #+#    #+#             */
/*   Updated: 2026/12/11 18:33:39 by jsauvain         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <string>
#include "gomoku/fonts.hpp"

enum class Mode {
    AgainstAI,
    Hotseat,
    AIAgainstAI
};

enum class Difficulty {
    Easy,
    Medium,
    Hard
};

enum class Opening {
    Standard,
    Pro,
    Swap
};

class Lobby {
    public:
        Lobby(const Fonts &fonts);

        void update_and_draw(void);
        
    private:
        bool        user_start = true;
        Mode        mode = Mode::AgainstAI;
        Difficulty  difficulty = Difficulty::Easy;
        Opening     selected_opening = Opening::Standard;
        bool        opening_edit = false;
        std::string opening_list;
        Fonts       fonts;
};
