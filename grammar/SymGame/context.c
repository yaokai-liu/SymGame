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

#include "generated/SymGame/action-table.gen.h"
#include "SymGame/enum.h"

SymGameContext *SymGameContext_new(const Allocator *allocator) {
  SymGameContext *context = allocator->calloc(1, sizeof(SymGameContext));
  context->allocator = allocator;
  context->ident_trie = CharTrie_new(allocator);
  context->name_array = Array_new(sizeof(char), SYMGAME_CTR_IDENT_ARRAY, allocator);
  context->ident_array = Array_new(sizeof(Identifier), SYMGAME_CTR_IDENT_ARRAY, allocator);
  context->type_tree = AVLTree_new(allocator, nullptr);
  context->var_tree = AVLTree_new(allocator, nullptr);
  context->index_stack = Stack_new(allocator);
  context->kernel = SGknl_new(allocator);
  context->name_space = nullptr;
  context->var_index = 0;
  return context;
}

void SymGameContext_state_action(SymGameContext *, const uint32_t state, Token *, const Allocator *) {
  switch (state) {
    case SymGame_state_DEFINE_Declaration_LEFT_CURLY_BRACKET_LAMBDA:
    case SymGame_state_DEFINE_Declaration_LEFT_CURLY_BRACKET_LEFT_PARENTHESIS_LAMBDA: {

    }
    case SymGame_state_DEFINE_IDENTIFIER_COLON_PROD:
    case SymGame_state_TYPEDEF_IDENTIFIER_COLON_PROD:
    case SymGame_state_THEOREM_Declaration_LEFT_CURLY_BRACKET_MEANS_PROD:
    case SymGame_state_DEFINE_Declaration_LEFT_CURLY_BRACKET_LAMBDA_LEFT_PARENTHESIS_IDENTIFIER_COLON_PROD: {

    }
  }
}

REFER(const Term) SymGameContext_add_type_var(SymGameContext *context, const char *name, const size_t length,
                                 const uint64_t level, const Allocator *) {
  REFER(const Term) var_term = SGknl_add_var_term(context->kernel, context->var_index, universe_term(level));
  REFER(const Term) type_var = SGknl_construct_type_var(context->kernel, var_term);

  REFER(Identifier) v_ident = CharTrie_get(context->ident_trie, name, length);
  if (!v_ident) {
    REFER(char) v_name = Array_last_virt(context->name_array) + 1;
    Array_append(context->name_array, name, length);
    Array_append(context->name_array, "\0", 1);
    const Identifier ident = { .name = v_name };
    Array_append(context->ident_array, &ident, 1);
    v_ident = Array_last_virt(context->ident_array);
    CharTrie_set(context->ident_trie, name, v_ident, 0);
  }
  AVLTree_set(context->type_tree, (uint64_t)v_ident, (void *)type_var);
  context->var_index += 1;
  return type_var;
}

REFER(const Term) SymGameContext_add_var_by_name(SymGameContext *context, const char *name, const size_t length,
                                         REFER(const Term) type, const Allocator *) {
  REFER(const Term) var_term = SGknl_add_var_term(context->kernel, context->var_index, type);
  REFER(Identifier) v_ident = CharTrie_get(context->ident_trie, name, length);
  if (!v_ident) {
    REFER(char) v_name = Array_last_virt(context->name_array) + 1;
    Array_append(context->name_array, name, length);
    Array_append(context->name_array, "\0", 1);
    const Identifier ident = { .name = v_name };
    Array_append(context->ident_array, &ident, 1);
    v_ident = Array_last_virt(context->ident_array);
    CharTrie_set(context->ident_trie, name, v_ident, 0);
  }
  AVLTree_set(context->var_tree, (uint64_t)v_ident, (void *)var_term);
  context->var_index += 1;
  return var_term;
}

REFER(const Term) SymGameContext_add_var_by_ident(SymGameContext *context, REFER(const Identifier) ident,
                                                  REFER(const Term) type, const Allocator *) {
  void *v_term = AVLTree_get(context->type_tree, (uint64_t) ident);
  if (v_term) {
    // TODO: multi-defined
    return nullptr;
  }
  v_term = AVLTree_get(context->var_tree, (uint64_t)ident);
  if (v_term) {
    // TODO: multi-defined
    return nullptr;
  }
  REFER(const Term) term = SGknl_add_var_term(context->kernel, context->var_index, type);
  if (SGknl_is_type(context->kernel, term)) {
    REFER(const Term) v_type_var = SGknl_construct_type_var(context->kernel, term);
    AVLTree_set(context->type_tree, (uint64_t)ident, (void *)v_type_var);
  } else {
    AVLTree_set(context->var_tree, (uint64_t)ident, (void *)term);
  }
  context->var_index += 1;
  return term;
}

REFER(const Term) SymGameContext_get_type_var(const SymGameContext *context, const REFER(Identifier) v_ident) {
  return AVLTree_get(context->type_tree, (uint64_t)v_ident);
}

REFER(const Term) SymGameContext_get_nontype_var(const SymGameContext *context, const REFER(Identifier) v_ident) {
  return AVLTree_get(context->var_tree, (uint64_t)v_ident);
}

REFER(const Term) SymGameContext_get_var(const SymGameContext *context, const REFER(Identifier) v_ident) {
  REFER(const Term) term = AVLTree_get(context->type_tree, (uint64_t)v_ident);
  if (term) { return term; }
  term =  AVLTree_get(context->var_tree, (uint64_t)v_ident);
  return term;
}

REFER(const Term) SymGameContext_get_ident_info(const SymGameContext *context, const REFER(Identifier) v_ident, SymGame_token_enum *type) {
  REFER(const Term) term = AVLTree_get(context->type_tree, (uint64_t)v_ident);
  if (term) { if (type) { *type = SymGame_TOKEN_TYPE; } return term; }
  term =  AVLTree_get(context->var_tree, (uint64_t)v_ident);
  if (term && type) { *type = SymGame_TOKEN_VARIABLE; }
  return term;
}

void SymGameContext_unbind_var(const SymGameContext *context, const REFER(Identifier) v_ident) {
  REFER(const Term) term = AVLTree_get(context->type_tree, (uint64_t)v_ident);
  if (term) { AVLTree_set(context->type_tree, (uint64_t)v_ident, nullptr); }
  else { AVLTree_set(context->var_tree, (uint64_t)v_ident, nullptr); }
}


