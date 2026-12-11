/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   board.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kiroussa <oss@dynamicdispat.ch>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 14:59:15 by kiroussa          #+#    #+#             */
/*   Updated: 2026/12/11 16:37:13 by kiroussa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>

enum class Cell : std::uint8_t
{
	Empty,
	Black,
	White,
	Border
};

constexpr Cell opponent(Cell c)
{
	return c == Cell::Black ? Cell::White : Cell::Black;
}

template <std::size_t N = 19>
class Board
{
	public:
		static constexpr std::size_t SIZE = N;
		static constexpr std::size_t STRIDE = N + 2;
		static constexpr std::size_t CELLS = STRIDE * STRIDE;

		constexpr Board()
		{
			cells_.fill(Cell::Empty);
			for (std::size_t i = 0; i < STRIDE; ++i)
			{
				cells_[i] = Cell::Border;
				cells_[(STRIDE - 1) * STRIDE + i] = Cell::Border;
				cells_[i * STRIDE] = Cell::Border;
				cells_[i * STRIDE + STRIDE - 1]   = Cell::Border;
			}
		}

		[[nodiscard]] constexpr Cell& operator[](std::size_t x, std::size_t y) noexcept
		{
			assert(x < N && y < N);
			return cells_[index(x, y)];
		}

		[[nodiscard]] constexpr const Cell& operator[](std::size_t x, std::size_t y) const noexcept
		{
			assert(x < N && y < N);
			return cells_[index(x, y)];
		}

		constexpr void place(std::size_t x, std::size_t y, Cell c) noexcept { (*this)[x, y] = c; }
		constexpr void remove(std::size_t x, std::size_t y) noexcept { (*this)[x, y] = Cell::Empty; }

		[[nodiscard]] constexpr bool is_win(std::size_t x, std::size_t y) const noexcept
		{
			const std::size_t i = index(x, y);

			const Cell who = cells_[i];
			if (who != Cell::Black && who != Cell::White)
				return false;

			for (std::ptrdiff_t d : dirs)
			{
				if (1 + ray(i, d, who) + ray(i, -d, who) >= 5)
					return true;
			}
			return false;
		}

		[[nodiscard]] static constexpr std::size_t index(std::size_t x, std::size_t y) noexcept
		{
			return (y + 1) * STRIDE + (x + 1);
		}

	private:
		constexpr int ray(std::size_t i, std::ptrdiff_t d, Cell who) const noexcept
		{
			int n = 0;
			for (i += d; cells_[i] == who; i += d) ++n;
			return n;
		}

		static constexpr std::array<std::ptrdiff_t, 4> dirs{
			1,                                       // horizontal
			static_cast<std::ptrdiff_t>(STRIDE),     // vertical
			static_cast<std::ptrdiff_t>(STRIDE) - 1, // anti-diagonal
			static_cast<std::ptrdiff_t>(STRIDE) + 1  // diagonal
		};

		std::array<Cell, CELLS> cells_;
};

static constexpr bool test_board()
{
    Board<> b;
    for (std::size_t x = 3; x < 8; ++x)
		b[x, 5] = Cell::Black;
    return b.is_win(5, 5);
}

static_assert(test_board());
static_assert(sizeof(Board<>) == 441);
