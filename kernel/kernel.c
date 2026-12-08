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
#include <Aldas/array.h>
#include <Aldas/avl-tree.h>
#include "kernel.h"
#include "SymGame/enum.h"

#define max(a, b) ((a) > (b) ? (a) : (b))

#define SYMGAME_TERM_CTR_COUNT (SYMGAME_TERM_CTR_END - SYMGAME_TERM_CTR_START - 1)
#define SYMGAME_TERM_CTR_OFFSET(termid) ((termid) - SYMGAME_TERM_CTR_START - 1)
#define SYMGAME_TERM_OFFSET_TO_ID(offset) ((offset) + SYMGAME_TERM_CTR_START + 1)

typedef struct Group {
  Array *array;
  AVLTree *tree;
} Group;

typedef struct SymGameKernel {
  const Allocator *allocator;
  SGknlErrInfo *errinfo;
  Group groups[SYMGAME_TERM_CTR_COUNT];
} SymGameKernel, SGknl;

#define SYMGAME_COMPOSE_PTR_VALUE_WIDTH  52
#define SYMGAME_COMPOSE_PTR_VALUE_MAX    (((size_t)1 << SYMGAME_COMPOSE_PTR_VALUE_WIDTH) - 1)
#define SYMGAME_COMPOSE_PTR_VALUE_MASK   SYMGAME_COMPOSE_PTR_VALUE_MAX
#define SYMGAME_COMPOSE_PTR_TYPE_MASK    (~SYMGAME_COMPOSE_PTR_VALUE_MAX)

#define SYMGAME_COMPOSE(type, value)   ((REFER(const Term))((size_t)(type) << SYMGAME_COMPOSE_PTR_VALUE_WIDTH | (value)))
#define SYMGAME_COMPOSE_GET_TYPE(ptr)  (((uintptr_t)term & SYMGAME_COMPOSE_PTR_TYPE_MASK) >> SYMGAME_COMPOSE_PTR_VALUE_WIDTH)
#define SYMGAME_COMPOSE_GET_VALUE(ptr) ((uintptr_t)term & SYMGAME_COMPOSE_PTR_VALUE_MASK)

inline REFER(const Term) universe_term(const uint64_t level) {
  if (level > SYMGAME_COMPOSE_PTR_VALUE_MAX) { return nullptr; }
  return (REFER(const Term))((size_t)SYMGAME_TERM_UNIVERSE << SYMGAME_COMPOSE_PTR_VALUE_WIDTH | level);
}

inline REFER(const Term) poly_universe_term(const uint64_t level) {
  if (level > SYMGAME_COMPOSE_PTR_VALUE_MAX) { return nullptr; }
  return (REFER(const Term))((size_t)SYMGAME_TERM_POLY_UNIVERSE << SYMGAME_COMPOSE_PTR_VALUE_WIDTH | level);
}

inline bool is_universe(REFER(const Term) term) {
  return SYMGAME_COMPOSE_GET_TYPE(term) == SYMGAME_TERM_UNIVERSE;
}

inline bool is_poly_universe(REFER(const Term) term) {
  return SYMGAME_COMPOSE_GET_TYPE(term) == SYMGAME_TERM_POLY_UNIVERSE;
}

inline uint64_t universe_level(REFER(const Term) term) {
  return SYMGAME_COMPOSE_GET_VALUE(term);
}

SGknl *SGknl_new(const Allocator *allocator) {
  SGknl *kernel = allocator->calloc(1, sizeof(SGknl));
  kernel->allocator = allocator;
  for (size_t i = 0; i < SYMGAME_TERM_CTR_COUNT; i++) {
    kernel->groups[i].array = Array_new(sizeof(const Term), SYMGAME_TERM_OFFSET_TO_ID(i), allocator);
    kernel->groups[i].tree = AVLTree_new(allocator, nullptr);
  }
  return kernel;
}
#define group_of(id) (&kernel->groups[SYMGAME_TERM_CTR_OFFSET(id)])

REFER(const Term) SGknl_get_term_type(const SGknl *kernel, REFER(const Term) term) {
  if (is_universe(term)) { return universe_term(universe_level(term) + 1); }
  if (is_poly_universe(term)) {
    const uint64_t max_level = universe_level(term);
    return universe_term(max_level ? max_level + 1 : 0);
  }
  const size_t id = get_refer_id(term);
  term = Array_virt2real(group_of(id)->array, term);
  return term->type;
}

REFER(const Term) SGknl_find_param(const SGknl *kernel, REFER(const Term) v_type, const uint64_t level) {
  const Group *group = group_of(SYMGAME_TERM_PARAMETER);
  AVLTree *sub_tree = AVLTree_get(group->tree, (uint64_t)v_type);
  if (!sub_tree) { return nullptr; }
  return AVLTree_get(sub_tree, (uint64_t)level);
}

REFER(const Term) SGknl_find_variable(const SGknl *kernel, REFER(const Term) v_type, const uint64_t index) {
  const Group *group = group_of(SYMGAME_TERM_VARIABLE);
  AVLTree *sub_tree = AVLTree_get(group->tree, (uint64_t)v_type);
  if (!sub_tree) { return nullptr; }
  return AVLTree_get(sub_tree, (uint64_t)index);
}

REFER(const Term) SGknl_find_dep_func_type(const SGknl *kernel, REFER(const Term) param_type, REFER(const Term) result_type) {
  const Group *group = group_of(SYMGAME_TERM_DEP_FUNC);
  AVLTree *sub_tree = AVLTree_get(group->tree, (uint64_t)param_type);
  if (!sub_tree) { return nullptr; }
  return AVLTree_get(sub_tree, (uint64_t)result_type);
}

REFER(const Term) SGknl_find_dep_pair_type(const SGknl *kernel, REFER(const Term) left_type, REFER(const Term) right_type) {
  const Group *group = group_of(SYMGAME_TERM_DEP_PAIR);
  AVLTree *sub_tree = AVLTree_get(group->tree, (uint64_t)left_type);
  if (!sub_tree) { return nullptr; }
  return AVLTree_get(sub_tree, (uint64_t)right_type);
}

REFER(const Term) SGknl_find_coproduct_type(const SGknl *kernel, REFER(const Term) left_type, REFER(const Term) right_type) {
  const Group *group = group_of(SYMGAME_TERM_COPRODUCT);
  AVLTree *sub_tree = AVLTree_get(group->tree, (uint64_t)left_type);
  if (!sub_tree) { return nullptr; }
  return AVLTree_get(sub_tree, (uint64_t)right_type);
}

REFER(const Term) SGknl_find_lambda_func(const SGknl *kernel, REFER(const Term) param, REFER(const Term) body) {
  const Group *group = group_of(SYMGAME_TERM_PARAMETER);
  AVLTree *sub_tree = AVLTree_get(group->tree, (uint64_t)param);
  if (!sub_tree) { return nullptr; }
  return AVLTree_get(sub_tree, (uint64_t)body);
}

REFER(const Term) SGknl_find_pair(const SGknl *kernel, REFER(const Term) left, REFER(const Term) right) {
  const Group *group = group_of(SYMGAME_TERM_PAIR);
  AVLTree *sub_tree = AVLTree_get(group->tree, (uint64_t)left);
  if (!sub_tree) { return nullptr; }
  return AVLTree_get(sub_tree, (uint64_t)right);
}

REFER(const Term) SGknl_find_copair_inl(const SGknl *kernel, REFER(const Term) left, REFER(const Term) right_type) {
  const Group *group = group_of(SYMGAME_TERM_COPAIR_LINJ);
  AVLTree *sub_tree = AVLTree_get(group->tree, (uint64_t)left);
  if (!sub_tree) { return nullptr; }
  return AVLTree_get(sub_tree, (uint64_t)right_type);
}

REFER(const Term) SGknl_find_copair_inr(const SGknl *kernel, REFER(const Term) left_type, REFER(const Term) right) {
  const Group *group = group_of(SYMGAME_TERM_COPAIR_RINJ);
  AVLTree *sub_tree = AVLTree_get(group->tree, (uint64_t)left_type);
  if (!sub_tree) { return nullptr; }
  return AVLTree_get(sub_tree, (uint64_t)right);
}

REFER(const Term) SGknl_add_param(const SGknl *kernel, REFER(const Term) v_type, const uint64_t level) {
  const Group *group = group_of(SYMGAME_TERM_PARAMETER);
  AVLTree *sub_tree = AVLTree_get(group->tree, (uint64_t)v_type);
  if (!sub_tree) {
    sub_tree = AVLTree_new(kernel->allocator, nullptr);
  }
  REFER(const Term) v_term = AVLTree_get(sub_tree, (uint64_t)level);
  if (!v_term) {
    const Term param = {
      .tag = SYMGAME_TERM_PARAMETER, .type = v_type,
      .value.var = {.index = -1, .level = level }
    };
    Array_append(group->array, &param, 1);
    v_term = Array_last_virt(group->array);
  }
  return v_term;
}

REFER(const Term) SGknl_add_variable(const SGknl *kernel, REFER(const Term) v_type, const uint64_t index) {
  const Group *group = group_of(SYMGAME_TERM_VARIABLE);
  AVLTree *sub_tree = AVLTree_get(group->tree, (uint64_t)v_type);
  if (!sub_tree) {
    sub_tree = AVLTree_new(kernel->allocator, nullptr);
  }
  REFER(const Term) v_term = AVLTree_get(sub_tree, (uint64_t)index);
  if (!v_term) {
    const Term variable = {
      .tag = SYMGAME_TERM_PARAMETER, .type = v_type,
      .value.var = {.index = index, .level = 0 }
    };
    Array_append(group->array, &variable, 1);
    v_term = Array_last_virt(group->array);
  }
  return v_term;
}

REFER(const Term) SGknl_add_dep_func_type(const SGknl *kernel, REFER(const Term) param_type, REFER(const Term) result_type) {
  const Group *group = group_of(SYMGAME_TERM_DEP_FUNC);
  AVLTree *sub_tree = AVLTree_get(group->tree, (uint64_t)param_type);
  if (!sub_tree) {
    sub_tree = AVLTree_new(kernel->allocator, nullptr);
  }
  REFER(const Term) v_term = AVLTree_get(sub_tree, (uint64_t)result_type);
  if (!v_term) {
    const Term type = {
      .tag = SYMGAME_TERM_DEP_FUNC, .type = universe_term(0),
      .value.depfunc = {.param = param_type, .result = result_type }
    };
    Array_append(group->array, &type, 1);
    v_term = Array_last_virt(group->array);
  }
  return v_term;
}

REFER(const Term) SGknl_add_dep_pair_type(const SGknl *kernel, REFER(const Term) left_type, REFER(const Term) right_type) {
  const Group *group = group_of(SYMGAME_TERM_DEP_PAIR);
  AVLTree *sub_tree = AVLTree_get(group->tree, (uint64_t)left_type);
  if (!sub_tree) {
    sub_tree = AVLTree_new(kernel->allocator, nullptr);
  }
  REFER(const Term) v_term = AVLTree_get(sub_tree, (uint64_t)right_type);
  if (!v_term) {
    const Term type = {
      .tag = SYMGAME_TERM_DEP_PAIR, .type = universe_term(0),
      .value.deppair = {.left = left_type, .right = right_type }
    };
    Array_append(group->array, &type, 1);
    v_term = Array_last_virt(group->array);
  }
  return v_term;
}

REFER(const Term) SGknl_add_coproduct_type(const SGknl *kernel, REFER(const Term) left_type, REFER(const Term) right_type) {
  const Group *group = group_of(SYMGAME_TERM_COPRODUCT);
  AVLTree *sub_tree = AVLTree_get(group->tree, (uint64_t)left_type);
  if (!sub_tree) {
    sub_tree = AVLTree_new(kernel->allocator, nullptr);
  }
  REFER(const Term) v_term = AVLTree_get(sub_tree, (uint64_t)right_type);
  if (!v_term) {
    const Term type = {
      .tag = SYMGAME_TERM_COPRODUCT, .type = universe_term(0),
      .value.coprod = {.left = left_type, .right = right_type }
    };
    Array_append(group->array, &type, 1);
    v_term = Array_last_virt(group->array);
  }
  return v_term;
}

REFER(const Term) SGknl_add_lambda_func(const SGknl *kernel, REFER(const Term) param, REFER(const Term) body) {
  const Group *group = group_of(SYMGAME_TERM_LAMBDA);
  AVLTree *sub_tree = AVLTree_get(group->tree, (uint64_t)param);
  if (!sub_tree) {
    sub_tree = AVLTree_new(kernel->allocator, nullptr);
  }
  REFER(const Term) v_term = AVLTree_get(sub_tree, (uint64_t)body);
  if (!v_term) {
    REFER(const Term) type = SGknl_add_dep_func_type(kernel, param->type, body->type);
    const Term func = {
      .tag = SYMGAME_TERM_LAMBDA, .type = type,
      .value.func = {.param = param, .body = body}
    };
    Array_append(group->array, &func, 1);
    v_term = Array_last_virt(group->array);
  }
  return v_term;
}

REFER(const Term) SGknl_add_pair(const SGknl *kernel, REFER(const Term) left, REFER(const Term) right) {
  const Group *group = group_of(SYMGAME_TERM_PAIR);
  AVLTree *sub_tree = AVLTree_get(group->tree, (uint64_t)left);
  if (!sub_tree) {
    sub_tree = AVLTree_new(kernel->allocator, nullptr);
  }
  REFER(const Term) v_term = AVLTree_get(sub_tree, (uint64_t)right);
  if (!v_term) {
    REFER(const Term) type = SGknl_add_dep_pair_type(kernel, left->type, right->type);
    const Term func = {
      .tag = SYMGAME_TERM_PAIR, .type = type,
      .value.pair = {.left = left, .right = right}
    };
    Array_append(group->array, &func, 1);
    v_term = Array_last_virt(group->array);
  }
  return v_term;
}

REFER(const Term) SGknl_add_copair_inl(const SGknl *kernel, REFER(const Term) left, REFER(const Term) right_type) {
  const Group *group = group_of(SYMGAME_TERM_COPAIR_LINJ);
  AVLTree *sub_tree = AVLTree_get(group->tree, (uint64_t)left);
  if (!sub_tree) {
    sub_tree = AVLTree_new(kernel->allocator, nullptr);
  }
  REFER(const Term) v_term = AVLTree_get(sub_tree, (uint64_t)right_type);
  if (!v_term) {
    REFER(const Term) type = SGknl_add_coproduct_type(kernel, left->type, right_type);
    const Term func = {
      .tag = SYMGAME_TERM_COPAIR_LINJ, .type = type,
      .value.copair = {.type = right_type, .term = left}
    };
    Array_append(group->array, &func, 1);
    v_term = Array_last_virt(group->array);
  }
  return v_term;
}

REFER(const Term) SGknl_add_copair_inr(const SGknl *kernel, REFER(const Term) left_type, REFER(const Term) right) {
  const Group *group = group_of(SYMGAME_TERM_COPAIR_RINJ);
  AVLTree *sub_tree = AVLTree_get(group->tree, (uint64_t)left_type);
  if (!sub_tree) {
    sub_tree = AVLTree_new(kernel->allocator, nullptr);
  }
  REFER(const Term) v_term = AVLTree_get(sub_tree, (uint64_t)right);
  if (!v_term) {
    REFER(const Term) type = SGknl_add_coproduct_type(kernel, left_type, right->type);
    const Term func = {
      .tag = SYMGAME_TERM_COPAIR_RINJ, .type = type,
      .value.copair = {.type = left_type, .term = right}
    };
    Array_append(group->array, &func, 1);
    v_term = Array_last_virt(group->array);
  }
  return v_term;
}

REFER(const Term) SGknl_add_depair(const SGknl *kernel, REFER(const Term) v_pair, const uint64_t member) {
  if (get_refer_id(v_pair) == SYMGAME_TERM_PAIR) {
    const Group *group = group_of(SYMGAME_TERM_PAIR);
    const Term *pair = Array_virt2real(group->array, v_pair);
    return member == SYMGAME_MEMBER_LEFT ? pair->value.pair.left : pair->value.pair.right;
  }
  const Group *group = group_of(SYMGAME_TERM_DEPAIR);
  AVLTree *sub_tree = AVLTree_get(group->tree, (uint64_t)member);
  if (!sub_tree) {
    sub_tree = AVLTree_new(kernel->allocator, nullptr);
  }
  REFER(const Term) v_term = AVLTree_get(sub_tree, (uint64_t)v_pair);
  if (!v_term) {
    const Group *pair_group = group_of(get_refer_id(v_pair));
    const Term *pair = Array_virt2real(pair_group->array, v_pair);
    if (get_refer_id(pair->type) != SYMGAME_TERM_PAIR) { return nullptr; }
    const Group *type_group = group_of(get_refer_id(pair->type));
    const Term *pair_type = Array_virt2real(type_group->array, v_pair);
    REFER(const Term) type = (member == SYMGAME_MEMBER_LEFT)
                           ? pair_type->value.deppair.left
                           : pair_type->value.deppair.right;
    const Term depair = {
      .tag = SYMGAME_TERM_DEPAIR, .type = type,
      .value.depair = {.pair = pair, .member = (void *)member }
    };
    Array_append(group->array, &depair, 1);
    v_term = Array_last_virt(group->array);
  }
  return v_term;
}


void SGknl_pop_last_term(const SGknl *kernel, Term *dest) {
  const Group *group = group_of(SYMGAME_TERM_PARAMETER);
  Array_pop_last(group->array, dest, 1, false);
  const SymGame_term_enum tag = dest->tag;
  AVLTree *top_tree = group->tree;
  switch (tag) {
    case SYMGAME_TERM_PAIR: {
      AVLTree *sub_tree = AVLTree_get(top_tree, (uint64_t)dest->value.pair.left);
      AVLTree_set(sub_tree, (uint64_t)dest->value.pair.right, nullptr);
      return;
    }
    case SYMGAME_TERM_LAMBDA: {
      AVLTree *sub_tree = AVLTree_get(top_tree, (uint64_t)dest->value.func.param);
      AVLTree_set(sub_tree, (uint64_t)dest->value.func.body, nullptr);
      return;
    }
    case SYMGAME_TERM_APPLY: {
      AVLTree *sub_tree = AVLTree_get(top_tree, (uint64_t)dest->value.appl.func);
      AVLTree_set(sub_tree, (uint64_t)dest->value.appl.arg, nullptr);
      return;
    }
    case SYMGAME_TERM_DEPAIR: {
      AVLTree *sub_tree = AVLTree_get(top_tree, (uint64_t)dest->value.depair.pair);
      AVLTree_set(sub_tree, (uint64_t)dest->value.depair.member, nullptr);
      return;
    }
    case SYMGAME_TERM_DECOPAIR: {
      AVLTree *sub_tree = AVLTree_get(top_tree, (uint64_t)dest->value.decopair.scrutinee);
      AVLTree_set(sub_tree, (uint64_t)dest->value.decopair.branch, nullptr);
      return;
    }
    case SYMGAME_TERM_BRANCH: {
      AVLTree *sub_tree = AVLTree_get(top_tree, (uint64_t)dest->value.branch.left);
      AVLTree_set(sub_tree, (uint64_t)dest->value.branch.right, nullptr);
      return;
    }
    case SYMGAME_TERM_PATH_APPLY: {
      AVLTree *sub_tree = AVLTree_get(top_tree, (uint64_t)dest->value.appl.func);
      AVLTree_set(sub_tree, (uint64_t)dest->value.appl.arg, nullptr);
      return;
    }
    case SYMGAME_TERM_VARIABLE: {
      AVLTree_set(top_tree, dest->value.var.index, nullptr);
      return;
    }
    case SYMGAME_TERM_COPAIR_LINJ:
    case SYMGAME_TERM_COPAIR_RINJ: {
      AVLTree *sub_tree = AVLTree_get(top_tree, (uint64_t)dest->value.copair.term);
      AVLTree_set(sub_tree, (uint64_t)dest->value.copair.type, nullptr);
      return;
    }
    default: { return; }
  }
}

REFER(const Term) SGknl_subst(const SGknl *kernel, REFER(const Term) term, const uint64_t index, REFER(const Term) const sub_term) {
  if (is_universe(term)) { return term; }
  const size_t id = get_refer_id(term);
  term = Array_virt2real(kernel->groups[SYMGAME_TERM_CTR_OFFSET(id)].array, term);
  if (!term) { return nullptr; }
  return nullptr;
}

REFER(const Term) SGknl_whnf(const SGknl *kernel, REFER(const Term) term) {
  return nullptr;
}
#ifdef DEBUG_PRINT
#include <stdio.h>

static void SGknl_print_core(const SGknl *kernel, REFER(const Term) term, uint32_t level);

void SGknl_print(const SGknl *kernel, REFER(const Term) term) {
  SGknl_print_core(kernel, term, 1);
}

void SGknl_print_core(const SGknl *kernel, REFER(const Term) term, uint32_t level) {
  if (is_universe(term)) { printf("Type%llu", universe_level(term)); return ; }
  const Term *r_term = Array_virt2real(kernel->term_array, term);
  switch (r_term->tag) {
    case SYMGAME_TERM_PAIR: {
      printf("Pair");
      printf("\n");
      for (uint32_t i = 0; i < level; i++) { printf("  "); }
      SGknl_print_core(kernel, r_term->value.pair.left, level + 1);
      printf("\n");
      for (uint32_t i = 0; i < level; i++) { printf("  "); }
      SGknl_print_core(kernel, r_term->value.pair.right, level + 1);
      return;
    }
    case SYMGAME_TERM_LAMBDA: {
      printf("Lambda");
      printf("\n");
      for (uint32_t i = 0; i < level; i++) { printf("  "); }
      SGknl_print_core(kernel, r_term->value.func.param, level + 1);
      printf("\n");
      for (uint32_t i = 0; i < level; i++) { printf("  "); }
      SGknl_print_core(kernel, r_term->value.func.body, level + 1);
      return;
    }
    case SYMGAME_TERM_APPLY: {
      printf("Appl(");
      printf("\n");
      for (uint32_t i = 0; i < level; i++) { printf("  "); }
      SGknl_print_core(kernel, r_term->value.appl.func, level + 1);
      printf("\n");
      for (uint32_t i = 0; i < level; i++) { printf("  "); }
      SGknl_print_core(kernel, r_term->value.appl.arg, level + 1);
      return;
    }
    case SYMGAME_TERM_DEPAIR: {
      printf("Depair");
      printf("\n");
      for (uint32_t i = 0; i < level; i++) { printf("  "); }
      SGknl_print_core(kernel, r_term->value.depair.pair, level + 1);
      printf("\n");
      for (uint32_t i = 0; i < level; i++) { printf("  "); }
      SGknl_print_core(kernel, r_term->value.depair.member, level + 1);
      return;
    }
    case SYMGAME_TERM_DECOPAIR: {
      printf("match");
      printf("\n");
      for (uint32_t i = 0; i < level; i++) { printf("  "); }
      SGknl_print_core(kernel, r_term->value.decopair.scrutinee, level + 1);
      printf("\n");
      for (uint32_t i = 0; i < level; i++) { printf("  "); }
      SGknl_print_core(kernel, r_term->value.decopair.branch, level + 1);

      return;
    }
    case SYMGAME_TERM_BRANCH: {
      printf("case inl: {");
      printf("\n");
      for (uint32_t i = 0; i < level; i++) { printf("  "); }
      SGknl_print_core(kernel, r_term->value.branch.left, level + 1);
      printf("}\ncase inr {");
      for (uint32_t i = 0; i < level; i++) { printf("  "); }
      SGknl_print_core(kernel, r_term->value.branch.right, level + 1);
      printf("\n");
      printf("}");
      return;
    }
    case SYMGAME_TERM_PATH_APPLY: {
      printf("PathAppl");
      printf("\n");
      for (uint32_t i = 0; i < level; i++) { printf("  "); }
      SGknl_print_core(kernel, r_term->value.appl.func, level + 1);
      printf("\n");
      for (uint32_t i = 0; i < level; i++) { printf("  "); }
      SGknl_print_core(kernel, r_term->value.appl.arg, level + 1);
      return;
    }
    case SYMGAME_TERM_VARIABLE: {
      printf("Variable(%llu)", r_term->value.var.index);
      printf("\n");
      for (uint32_t i = 0; i < level; i++) { printf("  "); }
      SGknl_print_core(kernel, r_term->type, level + 1);
      return;
    }
    case SYMGAME_TERM_COPAIR_LINJ:
      break;
    case SYMGAME_TERM_COPAIR_RINJ:
      break;
    case SYMGAME_TERM_PARAMETER: {
      printf("Parameter(%llu)", r_term->value.var.level);
      printf("\n");
      for (uint32_t i = 0; i < level; i++) { printf("  "); }
      SGknl_print_core(kernel, r_term->type, level + 1);
      return;
    }
    case SYMGAME_TERM_CONST: {
      printf("Const(%llu)", r_term->value.cst.index);
      printf("\n");
      for (uint32_t i = 0; i < level; i++) { printf("  "); }
      SGknl_print_core(kernel, r_term->type, level + 1);
      return;
    }
    case SYMGAME_TERM_TYPE: {
      REFER(const TypeRecord) v_record = r_term->value.type.record;
      const TypeRecord *record = Array_virt2real(kernel->type_record_array, v_record);
      switch (r_term->value.type.kind) {
        case SYMGAME_TYPE_PATH: {
          const PairTerm *pair = Array_virt2real(kernel->path_pair_array, record->path.pair);
          printf("Path");
          printf("\n");
          for (uint32_t i = 0; i < level; i++) { printf("  "); }
          SGknl_print_core(kernel, pair->left, level + 1);
          printf("\n");
          for (uint32_t i = 0; i < level; i++) { printf("  "); }
          SGknl_print_core(kernel, pair->right, level + 1);
          printf("\n");
          for (uint32_t i = 0; i < level; i++) { printf("  "); }
          SGknl_print_core(kernel, record->path.habitat, level + 1);
          return;
        }
        case SYMGAME_TYPE_DEP_FUNC: {
          printf("Prod");
          printf("\n");
          for (uint32_t i = 0; i < level; i++) { printf("  "); }
          SGknl_print_core(kernel, record->func.param, level + 1);
          printf("\n");
          for (uint32_t i = 0; i < level; i++) { printf("  "); }
          SGknl_print_core(kernel, record->func.result, level + 1);
          return;
        }
        case SYMGAME_TYPE_DEP_PAIR: {
          printf("Sum");
          printf("\n");
          for (uint32_t i = 0; i < level; i++) { printf("  "); }
          SGknl_print_core(kernel, record->pair.left, level + 1);
          printf("\n");
          for (uint32_t i = 0; i < level; i++) { printf("  "); }
          SGknl_print_core(kernel, record->pair.right, level + 1);
          return;
        }
        case SYMGAME_TYPE_COPRODUCT: {
          printf("Coprod");
          SGknl_print_core(kernel, record->coprod.left, level + 1);
          printf("\n");
          for (uint32_t i = 0; i < level; i++) { printf("  "); }
          SGknl_print_core(kernel, record->coprod.right, level + 1);
          return;
        }
        case SYMGAME_TYPE_TYPE_APPLY: {
          printf("Apply");
          printf("\n");
          for (uint32_t i = 0; i < level; i++) { printf("  "); }
          SGknl_print_core(kernel, record->appl.dep, level + 1);
          printf("\n");
          for (uint32_t i = 0; i < level; i++) { printf("  "); }
          SGknl_print_core(kernel, record->appl.arg, level + 1);
          return;
        }
        case SYMGAME_TYPE_TYPE_VAR: {
          printf("Variable(%llu)", r_term->value.var.index);
          printf("\n");
          for (uint32_t i = 0; i < level; i++) { printf("  "); }
          SGknl_print_core(kernel, r_term->type, level + 1);
          return;
        }
        default: {}
      }
    }
    default: {}
  }
}
#endif
