/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jsauvain <jsauvain@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 18:00:11 by kiroussa          #+#    #+#             */
/*   Updated: 2026/12/11 16:36:19 by kiroussa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <autonixgl.hpp>
#include <raylib.h>
#include "gomoku/window.hpp"
#include "gomoku/lobby.hpp"
#include "gomoku/board.hpp"
#include <print>

int	main(void) {
	autonixgl::init();

	if (!create_window()) {
		std::println(stderr, "Error initializing window.");
		return 1;
	}

	Lobby lobby;
	while (!WindowShouldClose()) {
		BeginDrawing();
		lobby.update_and_draw();
		EndDrawing();
	}
	CloseWindow();

	return 0;
}
