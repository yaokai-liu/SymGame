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
 * Filename: symtable.c
 * Creator: Yaokai Liu
 * Create Date: 2026-12-06
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#include "symtable.h"

#include "token.h"
#include "generated/terminals.gen.h"
#include "SymGame/enum.h"


Symtable *Symtable_new(const Allocator *allocator) {
  Symtable *symtable = allocator->calloc(1, sizeof(Symtable));
  symtable->allocator = allocator;
  symtable->pattern_trie = CharTrie_new(allocator);
  symtable->terminal_tree = AVLTree_new(allocator, nullptr);
  symtable->pattern_array = Array_new(sizeof(const char), SYMGAME_CTR_PATTERN_ARRAY, allocator);
  Array_append(symtable->pattern_array, "\0", 1);
  symtable->terminal_array = Array_new(sizeof(Terminal), SYMGAME_CTR_TERMINAL_ARRAY, allocator);
  // TODO: SYMGAME_TERMINALS should not be add when Symtable initial
  for (uint32_t i = 0; i < SYMGAME_TERMINAL_COUNT; i ++) {
    const Terminal *keyword = &SYMGAME_TERMINALS[i];
    Symtable_add_terminal(symtable, keyword, allocator);
  }
  return symtable;
}

const Terminal *Symtable_add_terminal(const Symtable * symtable, const Terminal *terminal, const Allocator *allocator) {
  REFER(char) v_pattern = Array_last_virt(symtable->pattern_array) + 1;
  Array_append(symtable->pattern_array, terminal->pattern, terminal->length);
  Array_append(symtable->pattern_array, "\0", 1);
  CharTrie_set(symtable->pattern_trie, terminal->pattern, v_pattern, terminal->length);
  Array_append(symtable->terminal_array, terminal, 1);
  Terminal *r_terminal = Array_last_real(symtable->terminal_array);
  r_terminal->pattern = v_pattern;
  REFER(const Terminal) v_terminal = Array_real2virt(symtable->terminal_array, r_terminal);
  AVLTree_set(symtable->terminal_tree, (uint64_t)v_pattern, (void *)v_terminal);
  return r_terminal;
}

inline const Terminal *Symtable_get_terminal_by_pattern(const Symtable * symtable, const char *pattern) {
  REFER(const char) v_pattern = CharTrie_match(symtable->pattern_trie, pattern, 0);
  if (v_pattern) {
    REFER(const Terminal) v_terminal = AVLTree_get(symtable->terminal_tree, (uint64_t)v_pattern);
    const Terminal *terminal = Array_virt2real(symtable->terminal_array, v_terminal);
    if (terminal->exclude && terminal->exclude(pattern + terminal->length)) {
      return nullptr;
    }
    return terminal;
  }
  return nullptr;
}

inline const Terminal *Symtable_get_terminal_by_ident(const Symtable * symtable, REFER(const char) v_ident) {
  REFER(const Terminal) v_terminal = AVLTree_get(symtable->terminal_tree, (uint64_t)v_ident);
  const Terminal *terminal = Array_virt2real(symtable->terminal_array, v_terminal);
  return terminal;
}

void Symtable_rewrite_pattern(Symtable * symtable, const char * v_ident, SymGame_token_enum type, void *value) {
  REFER(const Terminal) v_terminal = AVLTree_get(symtable->terminal_tree, (uint64_t)v_ident);
  Terminal *r_terminal = Array_virt2real(symtable->terminal_array, v_terminal);
  r_terminal->value = value;
  r_terminal->type = type;
  symtable->has_rewritten = true;
}

const char *Symtable_get_pattern(const Symtable *symtable, REFER(const char) v_ident) {
  return Array_virt2real(symtable->pattern_array, v_ident);
}

void Symtable_destroy(Symtable *symtable) {
  CharTrie_destroy(symtable->pattern_trie);
  AVLTree_destroy(symtable->terminal_tree, nullptr);
  releasePrimeArray(symtable->pattern_array);
  releasePrimeArray(symtable->terminal_array);
  symtable->allocator->free(symtable);
}
