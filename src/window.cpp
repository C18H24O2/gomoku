/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jsauvain <jsauvain@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 15:38:43 by jsauvain          #+#    #+#             */
/*   Updated: 2026/12/11 17:34:00 by jsauvain         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <raylib.h>

bool create_window() {
	SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_WINDOW_HIDDEN | FLAG_MSAA_4X_HINT);
	InitWindow(1280, 720, "Gomoku");
	if (!IsWindowReady()) {
		return false;
	}
	MaximizeWindow();
	ClearWindowState(FLAG_WINDOW_HIDDEN);
	SetExitKey(KEY_NULL);
	SetTargetFPS(60);
	return true;
}
