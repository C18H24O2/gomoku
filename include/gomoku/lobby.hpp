/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lobby.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jsauvain <jsauvain@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 15:45:50 by jsauvain          #+#    #+#             */
/*   Updated: 2026/12/09 18:41:00 by jsauvain         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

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

class Lobby {
    public:
        Lobby(void);

        void update_and_draw(void);
        
    private:
        // bool        user_start;
        Mode        mode = Mode::AgainstAI;
        // Difficulty  difficulty;

        void draw_title(float lobby_pos_x, float title_pos_y);
        void draw_mode(float lobby_pos_x, float title_pos_y, float screen_width);
};