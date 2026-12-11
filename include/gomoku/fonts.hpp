/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fonts.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jsauvain <jsauvain@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 14:29:25 by jsauvain          #+#    #+#             */
/*   Updated: 2026/12/11 18:33:56 by jsauvain         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <raylib.h>

struct Fonts {
    Font title;
    Font text;
    Font ui;
};

Fonts   load_fonts(void);
void    unload_fonts(const Fonts &fonts);
