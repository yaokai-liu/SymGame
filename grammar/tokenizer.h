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
 * Filename: tokenizer.h
 * Creator: Yaokai Liu
 * Create Date: 2026-11-30
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#ifndef SYMGAME_TOKENIZER_H
#define SYMGAME_TOKENIZER_H
#include <allocator.h>
#include "errinfo.h"
#include "symtable.h"
#include "token.h"

typedef struct Tokenizer Tokenizer;
Tokenizer *Tokenizer_new(const char *src, Symtable *symtable, const Allocator *allocator);
uint32_t Tokenizer_next(Tokenizer *tokenizer, Token *token, ErrInfo *errInfo, const Allocator *allocator);
void Tokenizer_reset(Tokenizer *tokenizer, Location *pos);

void Tokenizer_destroy(Tokenizer *tokenizer);

#endif //SYMGAME_TOKENIZER_H
