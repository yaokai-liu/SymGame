/**
 * License
 *
 * SymGame - A Formal Verification in C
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
 * Module Name: kernel
 * Filename: kernel.c
 * Creator: Yaokai Liu
 * Create Date: 2026-11-26
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#include "term.h"
#include <allocator.h>
#include "SymGame/kernel.h"
#include "Aldas/avl-tree.h"
#include <Aldas/array.h>
#include "SymGame/enum.h"
#include "term.h"

#define max(a, b) ((a) > (b) ? (a) : (b))

typedef struct SymGameKernel {
  SGknlErrInfo errinfo;
  const Allocator *allocator;
  Array *term_array;
  Array *type_record_array;
  AVLTree *dep_func_type_tree;
  AVLTree *dep_pair_type_tree;
  AVLTree *coproduct_type_tree;
  AVLTree *type_trees[5];
  AVLTree *path_type_tree;
} SymGameKernel, SGknl;

SGknl *SGknl_new(const Allocator *allocator) {
  SGknl *kernel = allocator->calloc(1, sizeof(SGknl));
  kernel->allocator = allocator;
  kernel->term_array = Array_new(sizeof(Term), SYMGAME_CTR_TERM_ARRAY, allocator);
  kernel->type_record_array = Array_new(sizeof(TypeRecord), SYMGAME_CTR_TYPE_ARRAY, allocator);
  kernel->dep_func_type_tree = AVLTree_new(allocator, nullptr);
  kernel->dep_pair_type_tree = AVLTree_new(allocator, nullptr);
  kernel->coproduct_type_tree = AVLTree_new(allocator, nullptr);
  kernel->path_type_tree = AVLTree_new(allocator, nullptr);
  return kernel;
}

#define UNIVERSE_TYPE(level)    ((Term *)(((size_t)SYMGAME_TERM_UNIVERSE) << 52 | (level)))

static size_t SGknl_get_term_level(const SGknl *kernel, REFER(Term) term) {
  do {
    if ((size_t)term >> 52 == SYMGAME_TERM_UNIVERSE) {
      return ((size_t)term & (((size_t)1 << 52) - 1)) + 1;
    }
    term = Array_virt2real(kernel->term_array, term);
    if ((size_t)term->type >> 52 == SYMGAME_TERM_UNIVERSE) {
      return (size_t)term->type & (((size_t)1 << 52) - 1);
    }
    term = term->type;
  } while (true);
}

REFER(Term) SGknl_add_normal_type(const SGknl *kernel, REFER(Term) arg1, REFER(Term) arg2, uint32_t kind) {
  if (kind < SYMGAME_TYPE_DEP_FUNC || kind > SYMGAME_TYPE_COPRODUCT) { return nullptr; }
  AVLTree *top_tree = kernel->type_trees[kind - SYMGAME_TYPE_DEP_FUNC];
  AVLTree* sub_tree = AVLTree_get(top_tree, (uint64_t)arg1);
  if (!sub_tree) {
    sub_tree = AVLTree_new(kernel->allocator, nullptr);
    AVLTree_set(top_tree, (uint64_t)arg1, sub_tree);
  }
  Term *type_term = AVLTree_get(sub_tree, (uint64_t)arg2);
  if (!type_term) {
    const size_t param_lvl  = SGknl_get_term_level(kernel, arg1);
    const size_t result_lvl = SGknl_get_term_level(kernel, arg2);
    const size_t term_lvl = max(param_lvl, result_lvl);
    TypeRecord record;
    switch (kind) {
      case SYMGAME_TYPE_DEP_FUNC:
      case SYMGAME_TYPE_FUNCTION: { record.func = (FuncTypeTerm){ .param = arg1, .result = arg2 }; break; }
      case SYMGAME_TYPE_DEP_PAIR:
      case SYMGAME_TYPE_PRODUCT:
      case SYMGAME_TYPE_COPRODUCT: { record.coprod = (CoprodTypeTerm){ .left = arg1, .right = arg2 }; break; }
      default: { return nullptr; }
    }
    Array_append(kernel->type_record_array, &record, 1);
    REFER(TypeRecord) v_record = Array_last_virt(kernel->type_record_array);
    const Term term = {
      .value.type = {.record = v_record, .kind = kind, .level = term_lvl},
      .type =UNIVERSE_TYPE(term_lvl), .tag = SYMGAME_TERM_TYPE
    };
    Array_append(kernel->term_array, &term, 1);
    type_term = Array_last_virt(kernel->term_array);
    AVLTree_set(sub_tree, (uint64_t)arg2, type_term);
  }
  return type_term;
}

REFER(Term) SGknl_add_path_type(const SGknl *kernel, REFER(Term) left, REFER(Term) right, REFER(Term) habitat) {
  AVLTree* mid_tree = AVLTree_get(kernel->path_type_tree, (uint64_t)habitat);
  if (!mid_tree) {
    mid_tree = AVLTree_new(kernel->allocator, nullptr);
    AVLTree_set(kernel->path_type_tree, (uint64_t)habitat, mid_tree);
  }
  AVLTree* sub_tree = AVLTree_get(mid_tree, (uint64_t)left);
  if (!sub_tree) {
    sub_tree = AVLTree_new(kernel->allocator, nullptr);
    AVLTree_set(mid_tree, (uint64_t)left, sub_tree);
  }
  Term *type_term = AVLTree_get(sub_tree, (uint64_t)right);
  if (!type_term) {
    const size_t term_lvl = SGknl_get_term_level(kernel, habitat);
    const TypeRecord record = {.pair = { .left = left, .right = right }};
    Array_append(kernel->type_record_array, &record, 1);
    REFER(TypeRecord) v_record = Array_last_virt(kernel->type_record_array);
    const Term term = {
      .value.type = {.record = v_record, .kind = SYMGAME_TYPE_DEP_FUNC, .level = term_lvl},
      .type =UNIVERSE_TYPE(term_lvl), .tag = SYMGAME_TERM_TYPE
    };
    Array_append(kernel->term_array, &term, 1);
    type_term = Array_last_virt(kernel->term_array);
    AVLTree_set(sub_tree, (uint64_t)right, type_term);
  }
  return type_term;
}

