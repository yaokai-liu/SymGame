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
 * Module Name: grammar
 * Filename: error.h
 * Creator: Yaokai Liu
 * Create Date: 2026-11-29
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#ifndef SYMGAME_ERROR_H
#define SYMGAME_ERROR_H
#include <stdint.h>
#include "token.h"
typedef struct ErrInfo {
  Location start;
  Location end;
  uint32_t code;
  uint32_t state;
  uint32_t token;
  uint32_t info;
} ErrInfo;

#endif //SYMGAME_ERROR_H
