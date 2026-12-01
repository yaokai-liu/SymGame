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
 * Module Name: grammar/SymGame
 * Filename: context.c
 * Creator: Yaokai Liu
 * Create Date: 2026-12-01
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#include "context.h"
#include <Aldas/key_t.h>
#include "SymGame/enum.h"

SymGameContext *SymGameContext_new(const Allocator *allocator) {
  SymGameContext *context = allocator->calloc(1, sizeof(SymGameContext));
  context->allocator = allocator;
  context->ident_trie = CharTrie_new(allocator);
  context->ident_array = Array_new(sizeof(char), SYMGAME_CTR_IDENT_ARRAY, allocator);
  context->term_array = Array_new(sizeof(Term), SYMGAME_CTR_TERM_ARRAY, allocator);
  context->type_array = Array_new(sizeof(Type), SYMGAME_CTR_TYPE_ARRAY, allocator);
  context->var_array = Array_new(sizeof(Identifier), SYMGAME_CTR_TYPE_ARRAY, allocator);
  return context;
}

void SymGameContext_state_action(SymGameContext *context, uint32_t state, Token *, const Allocator *allocator) {

}
