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
 * Filename: symtable.h
 * Creator: Yaokai Liu
 * Create Date: 2026-12-06
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#ifndef SYMGAME_SYMTABLE_H
#define SYMGAME_SYMTABLE_H
#include <allocator.h>
#include <Aldas/array.h>
#include <Aldas/avl-tree.h>
#include <Aldas/char-trie.h>

#include "token.h"

typedef struct Symtable {
  const Allocator *allocator;
  CharTrie *pattern_trie;
  Array * pattern_array;
  AVLTree *terminal_tree;
  Array * terminal_array;
  bool    has_rewritten;
} Symtable;

Symtable *Symtable_new(const Allocator *allocator);
const Terminal *Symtable_add_terminal(const Symtable *tokenizer, const Terminal *terminal, const Allocator *allocator);
const Terminal *Symtable_get_terminal_by_pattern(const Symtable * symtable, const char *pattern);
const Terminal *Symtable_get_terminal_by_ident(const Symtable * symtable, REFER(const char)v_ident);
const char *Symtable_get_pattern(const Symtable *symtable, REFER(const char) v_ident);
void Symtable_rewrite_pattern(Symtable * symtable, const char * v_ident, SymGame_token_enum type, void *value);
void Symtable_destroy(Symtable *symtable);
#endif //SYMGAME_SYMTABLE_H
