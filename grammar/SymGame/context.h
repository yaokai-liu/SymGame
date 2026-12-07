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
#include "kernel.h"
#include <Aldas/stack.h>
#include "errinfo.h"
#include "symtable.h"
#include "target.h"

typedef struct SymGameContext {
  const Allocator *allocator;
  ErrInfo * errinfo;
  Symtable *symtable;
  SymGameKernel *kernel;
  AVLTree * ident_tree;
  Array *param_array;
  size_t param_index;
  size_t var_index;
  REFER(const Identifier) name_space;
} SymGameContext, SGCtx;

SymGameContext *SymGameContext_new(Symtable *symtable, const Allocator *allocator);

void SymGameContext_state_action(SymGameContext *context, uint32_t state, Token *, const Allocator *allocator);

#endif //SYMGAME_CONTEXT_H
