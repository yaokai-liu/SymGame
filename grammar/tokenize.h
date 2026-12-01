/**
 * License
 *
 * SymGame - A Kind of Symbol Game
 * Copyright (C) 2026 Yaokai Liu
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published
 * by the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 * Project Name: SymGame
 * Module Name: grammar/tokenize
 * Filename: tokenize.h
 * Creator: Yaokai Liu
 * Create Date: 2026-11-30
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#ifndef SYMGAME_TOKENIZE_H
#define SYMGAME_TOKENIZE_H
#include "token.h"

uint32_t single_tokenize(const char * input, Token * result, const Allocator * allocator);
uint32_t pass_space(const char * input, uint32_t * lineno, uint32_t * column);

#endif //SYMGAME_TOKENIZE_H
