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
 * Filename: token.h
 * Creator: Yaokai Liu
 * Create Date: 2026-11-29
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#ifndef SYMGAME_TOKEN_H
#define SYMGAME_TOKEN_H
#include <stdint.h>
#include <allocator.h>
#include "generated/tokens.gen.h"
#include "pattern.h"

/// location of a Token in a file
typedef struct Location {
  /// Offset in kernel string
  uint32_t offset;
  /// line number in kernel file
  uint32_t lineno;
  /// column offset in the line in kernel file
  uint32_t column;
} Location;

typedef struct Terminal {
  SymGame_token_enum    type;
  uint32_t              length;
  const char *          pattern;
  void *                value;
  cmatch_t *            exclude;
} Terminal;

typedef struct Token {
  SymGame_token_enum    type;
  uint32_t              length;
  const char *          pattern;
  void *                value;
  cmatch_t *            exclude;
  Location              start;
  Location              end;
} Token;

static_assert(offsetof(Token, type) == offsetof(Terminal, type));
static_assert(sizeof(((Token*)nullptr)->type) == sizeof(((Terminal*)nullptr)->type));
static_assert(offsetof(Token, length) == offsetof(Terminal, length));
static_assert(sizeof(((Token*)nullptr)->length) == sizeof(((Terminal*)nullptr)->length));
static_assert(offsetof(Token, pattern) == offsetof(Terminal, pattern));
static_assert(sizeof(((Token*)nullptr)->pattern) == sizeof(((Terminal*)nullptr)->pattern));
static_assert(offsetof(Token, value) == offsetof(Terminal, value));
static_assert(sizeof(((Token*)nullptr)->value) == sizeof(((Terminal*)nullptr)->value));
static_assert(offsetof(Token, exclude) == offsetof(Terminal, exclude));
static_assert(sizeof(((Token*)nullptr)->exclude) == sizeof(((Terminal*)nullptr)->exclude));

typedef struct {
  REFER(char)   name;
} Identifier;


const char *get_name(uint16_t type);
void releaseToken(Token *token, const Allocator *allocator);


#endif //SYMGAME_TOKEN_H
