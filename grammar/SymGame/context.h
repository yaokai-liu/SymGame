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
 * Filename: context.h
 * Creator: Yaokai Liu
 * Create Date: 2026-11-29
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#ifndef SYMGAME_CONTEXT_H
#define SYMGAME_CONTEXT_H
#include <allocator.h>
#include <Aldas/array.h>
#include <Aldas/avl-tree.h>
#include <Aldas/char-trie.h>
#include "SymGame/kernel.h"
#include <Aldas/stack.h>
#include "errinfo.h"
#include "target.h"

typedef struct SymGameContext {
  const Allocator *allocator;
  ErrInfo * errinfo;
  CharTrie * ident_trie;
  Array * name_array;
  Array * ident_array;
  AVLTree * type_tree;
  AVLTree * var_tree;
  SGknl *kernel;
  Stack  * index_stack;
  size_t  var_index;
  REFER(const Identifier) name_space;
} SymGameContext, SGCtx;

SymGameContext *SymGameContext_new(const Allocator *allocator);

void SymGameContext_state_action(SymGameContext *context, uint32_t state, Token *, const Allocator *allocator);

REFER(const Term) SymGameContext_add_type_var(SymGameContext *context, const char *name, size_t length,
                                              uint64_t level, const Allocator *);
REFER(const Term) SymGameContext_add_var_by_name(SymGameContext *context, const char *name, size_t length,
                                                 REFER(const Term) type, const Allocator *);
REFER(const Term) SymGameContext_add_var_by_ident(SymGameContext *context, REFER(const Identifier) ident,
                                                  REFER(const Term) type, const Allocator *);
REFER(const Term) SymGameContext_get_type_var(const SymGameContext *context, const REFER(Identifier) v_ident);
REFER(const Term) SymGameContext_get_nontype_var(const SymGameContext *context, const REFER(Identifier) v_ident);
REFER(const Term) SymGameContext_get_var(const SymGameContext *context, const REFER(Identifier) v_ident);
REFER(const Term) SymGameContext_get_ident_info(const SymGameContext *context, const REFER(Identifier) v_ident, SymGame_token_enum *type);
void SymGameContext_unbind_var(const SymGameContext *context, const REFER(Identifier) v_ident);

#endif //SYMGAME_CONTEXT_H
