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
#include "tokenizer.h"
#include "generated/SymGame/action-table.gen.h"
#include "SymGame/enum.h"

SymGameContext *SymGameContext_new(Symtable *symtable, const Allocator *allocator) {
  SymGameContext *context = allocator->calloc(1, sizeof(SymGameContext));
  context->allocator = allocator;
  context->symtable = symtable;
  context->ident_tree = AVLTree_new(allocator, nullptr);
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
  // TODO
  context->var_index += 1;
  return type_var;
}

REFER(const Term) SymGameContext_add_var_by_name(SymGameContext *context, const char *name, const size_t length,
                                         REFER(const Term) type, const Allocator *) {
  REFER(const Term) var_term = SGknl_add_var_term(context->kernel, context->var_index, type);
  // TODO
  context->var_index += 1;
  return var_term;
}

REFER(const Term) SymGameContext_get_type_var(const SymGameContext *context, const REFER(Identifier) v_ident) {
  return AVLTree_get(context->ident_tree, (uint64_t)v_ident);
}

REFER(const Term) SymGameContext_get_nontype_var(const SymGameContext *context, const REFER(Identifier) v_ident) {
  return AVLTree_get(context->ident_tree, (uint64_t)v_ident);
}

REFER(const Term) SymGameContext_get_var(const SymGameContext *context, const REFER(Identifier) v_ident) {
  REFER(const Term) term = AVLTree_get(context->ident_tree, (uint64_t)v_ident);
  if (term) { return term; }
  term =  AVLTree_get(context->ident_tree, (uint64_t)v_ident);
  return term;
}

REFER(const Term) SymGameContext_get_ident_info(const SymGameContext *context, const REFER(Identifier) v_ident, SymGame_token_enum *type) {
  REFER(const Term) term = AVLTree_get(context->ident_tree, (uint64_t)v_ident);
  if (term) { if (type) { *type = SymGame_TOKEN_TYPE; } return term; }
  term =  AVLTree_get(context->ident_tree, (uint64_t)v_ident);
  if (term && type) { *type = SymGame_TOKEN_VARIABLE; }
  return term;
}

void SymGameContext_unbind_var(const SymGameContext *context, const REFER(Identifier) v_ident) {
  REFER(const Term) term = AVLTree_get(context->ident_tree, (uint64_t)v_ident);
  if (term) { AVLTree_set(context->ident_tree, (uint64_t)v_ident, nullptr); }
  else { AVLTree_set(context->ident_tree, (uint64_t)v_ident, nullptr); }
}
