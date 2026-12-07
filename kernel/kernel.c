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

typedef struct SymGameKernel {
  const Allocator *allocator;
  SGknlErrInfo *errinfo;
  Array *term_array;
  Array *path_pair_array;
  Array *type_record_array;
  AVLTree *type_trees[SYMGAME_BASIC_TYPE_COUNT];
  AVLTree *term_trees[SYMGAME_BASIC_TERM_COUNT];
} SymGameKernel, SGknl;

#define SYMGAME_COMPOSE_PTR_VALUE_WIDTH  52
#define SYMGAME_COMPOSE_PTR_VALUE_MAX    (((size_t)1 << SYMGAME_COMPOSE_PTR_VALUE_WIDTH) - 1)
#define SYMGAME_COMPOSE_PTR_VALUE_MASK   SYMGAME_COMPOSE_PTR_VALUE_MAX
#define SYMGAME_COMPOSE_PTR_TYPE_MASK    (~SYMGAME_COMPOSE_PTR_VALUE_MAX)

#define SYMGAME_COMPOSE(type, value)   ((REFER(const Term))((size_t)(type) << SYMGAME_COMPOSE_PTR_VALUE_WIDTH | (value)))
#define SYMGAME_COMPOSE_GET_TYPE(ptr)  (((uintptr_t)term & SYMGAME_COMPOSE_PTR_TYPE_MASK) >> SYMGAME_COMPOSE_PTR_VALUE_WIDTH)
#define SYMGAME_COMPOSE_GET_VALUE(ptr) ((uintptr_t)term & SYMGAME_COMPOSE_PTR_VALUE_MASK)

#define SYMGAME_MEMBER_LEFT  true
#define SYMGAME_MEMBER_RIGHT false

inline REFER(const Term) universe_term(const uint64_t level) {
  return (REFER(const Term))((size_t)SYMGAME_TERM_UNIVERSE << SYMGAME_COMPOSE_PTR_VALUE_WIDTH | level);
}

inline bool is_universe(REFER(const Term) term) {
  return SYMGAME_COMPOSE_GET_TYPE(term) == SYMGAME_TERM_UNIVERSE;
}

inline uint64_t universe_level(REFER(const Term) term) {
  return SYMGAME_COMPOSE_GET_VALUE(term);
}

SGknl *SGknl_new(const Allocator *allocator) {
  SGknl *kernel = allocator->calloc(1, sizeof(SGknl));
  kernel->allocator = allocator;
  kernel->term_array = Array_new(sizeof(Term), SYMGAME_CTR_TERM_ARRAY, allocator);
  kernel->path_pair_array = Array_new(sizeof(PairTerm), SYMGAME_CTR_TERM_ARRAY, allocator);
  kernel->type_record_array = Array_new(sizeof(TypeRecord), SYMGAME_CTR_TYPE_ARRAY, allocator);
  for (size_t i = 0; i < SYMGAME_BASIC_TYPE_COUNT; i++) {
    kernel->type_trees[i] = AVLTree_new(allocator, nullptr);
  }
  for (size_t i = 0; i < SYMGAME_BASIC_TERM_COUNT; i++) {
    kernel->term_trees[i] = AVLTree_new(allocator, nullptr);
  }
  return kernel;
}

REFER(const Term) SGknl_add_param(const SGknl *kernel, REFER(const Term) v_type, const uint64_t level) {
  Term param = {
    .tag = SYMGAME_TERM_PARAMETER, .type = v_type,
    .value.var = {.index = -1, .level = level }
  };
  Array_append(kernel->term_array, &param, 1);
  return Array_last_virt(kernel->term_array);
}

void SGknl_pop_last_term(const SGknl *kernel, Term *dest) {
  Array_pop_last(kernel->term_array, dest, 1, false);
  const SymGame_term_enum tag = dest->tag;
  if (tag >= SYMGAME_BASIC_TERM_COUNT) { return; }
  AVLTree *top_tree = kernel->term_trees[tag];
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

inline bool SGknl_is_type(const SGknl *kernel, REFER(const Term) term) {
  if (is_universe(term)) { return true; }
  const Term *r_term = Array_virt2real(kernel->term_array, term);
  REFER(const Term) type = r_term->type;
  if (is_universe(type)) { return true; }
  const Term *r_type = Array_virt2real(kernel->term_array, term);
  if (r_type->tag != SYMGAME_TERM_TYPE) { return false; }
  const TypeTerm *real_type = &r_term->value.type;
  switch (real_type->kind) {
    case SYMGAME_TYPE_DEP_FUNC: {
      const TypeRecord *record = Array_virt2real(kernel->type_record_array, real_type->record);
      const FuncTypeTerm *func_type = &record->func;
      return SGknl_is_type(kernel, func_type->result);
    }
    case SYMGAME_TYPE_TYPE_VAR: {
      // TODO
    }
    default: { return false; }
  }
}

inline bool SGknl_check_type(const SGknl *kernel, REFER(const Term) term) {
  REFER(const Term) type = SGknl_get_term_type(kernel, term);
  return is_universe(type);
}

REFER(const Term) SGknl_get_term_type(const SGknl *kernel, REFER(const Term) term) {
  if (is_universe(term)) { return universe_term(universe_level(term) + 1); }
  term = Array_virt2real(kernel->term_array, term);
  return term->type;
}

static size_t SGknl_get_term_level(const SGknl *kernel, REFER(const Term) term) {
  do {
    if (is_universe(term)) { return universe_level(term) + 1; }
    term = Array_virt2real(kernel->term_array, term);
    if (is_universe(term->type)) { return universe_level(term->type); }
    term = term->type;
  } while (true);
}

REFER(const Term) SGknl_construct_type_var(const SGknl *kernel, REFER(const Term) var) {
  AVLTree *top_tree = kernel->type_trees[SYMGAME_TYPE_TYPE_VAR];
  REFER(const Term) v_type_term = AVLTree_get(top_tree, (uint64_t)var);
  if (!v_type_term) {
    const size_t term_lvl  = SGknl_get_term_level(kernel, var);
    const TypeRecord record = {.var = {.target = var}};
    Array_append(kernel->type_record_array, &record, 1);
    REFER(TypeRecord) v_record = Array_last_virt(kernel->type_record_array);
    const Term term = {
      .value.type = {.record = v_record, .kind = SYMGAME_TYPE_TYPE_VAR, .level = term_lvl},
      .type =universe_term(term_lvl), .tag = SYMGAME_TERM_TYPE
    };
    Array_append(kernel->term_array, &term, 1);
    v_type_term = Array_last_virt(kernel->term_array);
    AVLTree_set(top_tree, (uint64_t)var, (void *)v_type_term);
  }
  return v_type_term;
}

REFER(const Term) SGknl_construct_binal_type(const SGknl *kernel, REFER(const Term) arg1, REFER(const Term) arg2, const uint32_t kind) {
  AVLTree *top_tree = kernel->type_trees[kind];
  AVLTree* sub_tree = AVLTree_get(top_tree, (uint64_t)arg1);
  if (!sub_tree) {
    sub_tree = AVLTree_new(kernel->allocator, nullptr);
    AVLTree_set(top_tree, (uint64_t)arg1, sub_tree);
  }
  REFER(const Term) v_type_term = AVLTree_get(sub_tree, (uint64_t)arg2);
  if (!v_type_term) {
    const size_t param_lvl  = SGknl_get_term_level(kernel, arg1);
    const size_t result_lvl = SGknl_get_term_level(kernel, arg2);
    const size_t term_lvl = max(param_lvl, result_lvl);
    TypeRecord record;
    switch (kind) {
      case SYMGAME_TYPE_DEP_FUNC: { record.func = (FuncTypeTerm){ .param = arg1, .result = arg2 }; break; }
      case SYMGAME_TYPE_COPRODUCT: { record.coprod = (CoprodTypeTerm){ .left = arg1, .right = arg2 }; break; }
      case SYMGAME_TYPE_DEP_PAIR: { record.pair = (CoprodTypeTerm){ .left = arg1, .right = arg2 }; break; }
      default: { return nullptr; }
    }
    Array_append(kernel->type_record_array, &record, 1);
    REFER(TypeRecord) v_record = Array_last_virt(kernel->type_record_array);
    const Term term = {
      .value.type = {.record = v_record, .kind = kind, .level = term_lvl},
      .type =universe_term(term_lvl), .tag = SYMGAME_TERM_TYPE
    };
    Array_append(kernel->term_array, &term, 1);
    v_type_term = Array_last_virt(kernel->term_array);
    AVLTree_set(sub_tree, (uint64_t)arg2, (void *)v_type_term);
  }
  return v_type_term;
}

REFER(const Term) SGknl_construct_path_type(const SGknl *kernel, REFER(const Term) left, REFER(const Term) right, REFER(const Term) habitat) {
  AVLTree *top_tree = kernel->type_trees[SYMGAME_TYPE_PATH];
  AVLTree* mid_tree = AVLTree_get(top_tree, (uint64_t)habitat);
  if (!mid_tree) {
    mid_tree = AVLTree_new(kernel->allocator, nullptr);
    AVLTree_set(top_tree, (uint64_t)habitat, mid_tree);
  }
  AVLTree* sub_tree = AVLTree_get(mid_tree, (uint64_t)left);
  if (!sub_tree) {
    sub_tree = AVLTree_new(kernel->allocator, nullptr);
    AVLTree_set(mid_tree, (uint64_t)left, sub_tree);
  }
  REFER(const Term) v_type_term = AVLTree_get(sub_tree, (uint64_t)right);
  if (!v_type_term) {
    const size_t term_lvl = SGknl_get_term_level(kernel, habitat);
    const TypeRecord pair = {.pair = { .left = left, .right = right }};
    Array_append(kernel->path_pair_array, &pair, 1);
    REFER(const PairTerm) v_pair = Array_last_virt(kernel->path_pair_array);
    const TypeRecord record = {.path = {.pair = v_pair, .habitat = habitat}};
    Array_append(kernel->type_record_array, &record, 1);
    REFER(const TypeRecord) v_record = Array_last_virt(kernel->type_record_array);
    const Term term = {
      .value.type = {.record = v_record, .kind = SYMGAME_TYPE_DEP_FUNC, .level = term_lvl},
      .type = universe_term(term_lvl), .tag = SYMGAME_TERM_TYPE
    };
    Array_append(kernel->term_array, &term, 1);
    v_type_term = Array_last_virt(kernel->term_array);
    AVLTree_set(sub_tree, (uint64_t)right, (void *)v_type_term);
  }
  return v_type_term;
}

REFER(const Term) SGknl_add_single_term(const SGknl *kernel, uint64_t index, uint64_t level, const uint32_t tag) {
  if (tag == SYMGAME_TERM_UNIVERSE) {
    return universe_term(level);
  }
  if (tag == SYMGAME_TERM_CONST) {
    AVLTree *top_tree = kernel->term_trees[SYMGAME_TERM_VARIABLE];
    AVLTree* sub_tree = AVLTree_get(top_tree, level);
    if (!sub_tree) {
      sub_tree = AVLTree_new(kernel->allocator, nullptr);
      AVLTree_set(top_tree, level, sub_tree);
    }
    REFER(const Term) v_term = AVLTree_get(sub_tree, index);
    return v_term;
  }
  return nullptr;
}

REFER(const Term) SGknl_add_var_term(const SGknl *kernel, const uint64_t index, REFER(const Term) type) {
  AVLTree *top_tree = kernel->term_trees[SYMGAME_TERM_VARIABLE];
  REFER(const Term) v_term = AVLTree_get(top_tree, index);
  if (!v_term) {
    const Term term = {
      .value.var = {.index = index, .level = 0 },
      .type = type, .tag = SYMGAME_TERM_VARIABLE
    };
    Array_append(kernel->term_array, &term, 1);
    v_term = Array_last_virt(kernel->term_array);
    AVLTree_set(top_tree, index, (void *)v_term);
  }
  return v_term;
}

REFER(const Term) SGknl_add_bin_term(const SGknl *kernel, REFER(const Term) arg1, REFER(const Term) arg2, const uint32_t tag) {
  AVLTree *top_tree = kernel->term_trees[tag];
  AVLTree* sub_tree = AVLTree_get(top_tree, (uint64_t)arg1);
  if (!sub_tree) {
    sub_tree = AVLTree_new(kernel->allocator, nullptr);
    AVLTree_set(top_tree, (uint64_t)arg1, sub_tree);
  }
  REFER(const Term) v_term = AVLTree_get(sub_tree, (uint64_t)arg2);
  if (!v_term) {
    const Term * r_left = Array_virt2real(kernel->term_array, arg1);
    const Term * r_right = Array_virt2real(kernel->term_array, arg2);
    Term term = { .tag = tag };
    switch (tag) {
      case SYMGAME_TERM_PAIR: {
        term.type = SGknl_construct_binal_type(kernel, arg1, r_right->type, SYMGAME_TYPE_DEP_PAIR);
        term.value.pair = (PairTerm){.left = arg1, .right = arg2 };
        break;
      }
      case SYMGAME_TERM_COPAIR_LINJ: {
        term.type = SGknl_construct_binal_type(kernel, r_left->type, arg2, SYMGAME_TYPE_COPRODUCT);
        term.value.copair = (CopairTerm){.term = arg1, .type = arg2 };
        break;
      }
      case SYMGAME_TERM_COPAIR_RINJ: {
        term.type = SGknl_construct_binal_type(kernel, arg2, r_left->type, SYMGAME_TYPE_COPRODUCT);
        term.value.copair = (CopairTerm){.term = arg1, .type = arg2 };
        break;
      }
      case SYMGAME_TERM_LAMBDA: {
        term.type = SGknl_construct_binal_type(kernel, arg1, r_right->type, SYMGAME_TYPE_DEP_FUNC);
        term.value.func = (LambdaTerm){.param = arg1, .body = arg2 };
        break;
      }
      case SYMGAME_TERM_APPLY: {
        const Term *type = Array_virt2real(kernel->term_array, r_left->type);
        if (type->tag != SYMGAME_TERM_TYPE) { return nullptr; }
        if (type->value.type.kind == SYMGAME_TYPE_DEP_FUNC) {
          // TODO
        } else if (type->value.type.kind == SYMGAME_TYPE_DEP_PAIR) {
          // TODO
        } else if (type->value.type.kind == SYMGAME_TYPE_PATH) {
          // TODO
        } else {
          return nullptr;
        }
        term.type = nullptr;
        term.value.appl = (ApplyTerm){.func = arg1, .arg = arg2 };
        break;
      }
      case SYMGAME_TERM_DEPAIR: {
        // TODO
        break;
      }
      case SYMGAME_TERM_DECOPAIR: {
        // TODO
        break;
      }
      case SYMGAME_TERM_BRANCH: {
        // TODO
        break;
      }
      default: { return nullptr; }
    }
    Array_append(kernel->term_array, &term, 1);
    v_term = Array_last_virt(kernel->term_array);
    AVLTree_set(sub_tree, (uint64_t)arg2, (void *)v_term);
  }
  return v_term;
}

REFER(const Term) SGknl_subst(const SGknl *kernel, REFER(const Term) const term, const uint64_t index, REFER(const Term) const sub_term) {
  if (is_universe(term)) { return term; }
  REFER(const Term) const r_term = Array_virt2real(kernel->term_array, term);
  if (!r_term) { return nullptr; }

  switch (r_term->tag) {
    case SYMGAME_TERM_UNIVERSE: { return nullptr; }
    case SYMGAME_TERM_CONST: { return r_term; }
    case SYMGAME_TERM_VARIABLE: {
      if (r_term->value.var.index == index) { return sub_term; }
      return r_term;
    }
    case SYMGAME_TERM_TYPE: {
      REFER(const TypeRecord) record = r_term->value.type.record;
      record = Array_virt2real(kernel->type_record_array, record);
      switch (r_term->value.type.kind) {
        case SYMGAME_TYPE_DEP_FUNC: {
          REFER(const Term) param = record->func.param;
          REFER(const Term) result = record->func.result;
          param = SGknl_subst(kernel, param, index, sub_term);
          result = SGknl_subst(kernel, result, index, sub_term);
          return SGknl_construct_binal_type(kernel, param, result, SYMGAME_TYPE_DEP_FUNC);
        }
        case SYMGAME_TYPE_DEP_PAIR: {
          REFER(const Term) left = record->pair.left;
          REFER(const Term) right = record->pair.right;
          left = SGknl_subst(kernel, left, index, sub_term);
          right = SGknl_subst(kernel, right, index, sub_term);
          return SGknl_construct_binal_type(kernel, left, right, SYMGAME_TYPE_DEP_PAIR);
        }
        case SYMGAME_TYPE_COPRODUCT: {
          REFER(const Term) left = record->coprod.left;
          REFER(const Term) right = record->coprod.right;
          left = SGknl_subst(kernel, left, index, sub_term);
          right = SGknl_subst(kernel, right, index, sub_term);
          return SGknl_construct_binal_type(kernel, left, right, SYMGAME_TYPE_COPRODUCT);
        }
        case SYMGAME_TYPE_PATH: {
          const PairTerm *pair = Array_virt2real(kernel->path_pair_array, record->path.pair);
          REFER(const Term) left = pair->left;
          REFER(const Term) right = pair->right;
          REFER(const Term) habitat = record->path.habitat;
          left = SGknl_subst(kernel, left, index, sub_term);
          right = SGknl_subst(kernel, right, index, sub_term);
          habitat = SGknl_subst(kernel, habitat, index, sub_term);
          return SGknl_construct_path_type(kernel, left, right, habitat);
        }
        case SYMGAME_TYPE_UNIVERSE:
        case SYMGAME_TYPE_TYPE_VAR: {
          if (r_term->value.var.index == index) { return sub_term; }
          return term;
        }
        default: { return nullptr; }
      }
    }
    case SYMGAME_TERM_LAMBDA: {
      REFER(const Term) param = r_term->value.func.param;
      REFER(const Term) body = r_term->value.func.body;
      param = SGknl_subst(kernel, param, index, sub_term);
      body = SGknl_subst(kernel, body, index, sub_term);
      return SGknl_add_bin_term(kernel, param, body, SYMGAME_TERM_LAMBDA);
    }
    case SYMGAME_TERM_APPLY: {
      REFER(const Term) func = r_term->value.appl.func;
      REFER(const Term) aarg = r_term->value.appl.arg;
      func = SGknl_subst(kernel, func, index, sub_term);
      aarg = SGknl_subst(kernel, aarg, index, sub_term);
      return SGknl_add_bin_term(kernel, func, aarg, SYMGAME_TERM_APPLY);
    }
    case SYMGAME_TERM_PAIR: {
      REFER(const Term) left = r_term->value.pair.left;
      REFER(const Term) right = r_term->value.pair.right;
      left = SGknl_subst(kernel, left, index, sub_term);
      right = SGknl_subst(kernel, right, index, sub_term);
      return SGknl_add_bin_term(kernel, left, right, SYMGAME_TERM_PAIR);
    }
    case SYMGAME_TERM_COPAIR_LINJ: {
      REFER(const Term) co_term = r_term->value.copair.term;
      REFER(const Term) type = r_term->value.copair.type;
      co_term = SGknl_subst(kernel, co_term, index, sub_term);
      type = SGknl_subst(kernel, type, index, sub_term);
      return SGknl_add_bin_term(kernel, co_term, type, SYMGAME_TERM_COPAIR_LINJ);
    }
    case SYMGAME_TERM_COPAIR_RINJ: {
      REFER(const Term) co_term = r_term->value.copair.term;
      REFER(const Term) type = r_term->value.copair.type;
      co_term = SGknl_subst(kernel, co_term, index, sub_term);
      type = SGknl_subst(kernel, type, index, sub_term);
      return SGknl_add_bin_term(kernel, co_term, type, SYMGAME_TERM_COPAIR_RINJ);
    }
    case SYMGAME_TERM_DEPAIR: {
      REFER(const Term) pair = r_term->value.depair.pair;
      REFER(const Term) member = r_term->value.depair.member;
      pair = SGknl_subst(kernel, pair, index, sub_term);
      member = SGknl_subst(kernel, member, index, sub_term);
      return SGknl_add_bin_term(kernel, pair, member, SYMGAME_TERM_DEPAIR);
    }
    case SYMGAME_TERM_DECOPAIR: {
      REFER(const Term) scrutinee = r_term->value.decopair.scrutinee;
      REFER(const Term) branch = r_term->value.decopair.branch;
      scrutinee = SGknl_subst(kernel, scrutinee, index, sub_term);
      branch = SGknl_subst(kernel, branch, index, sub_term);
      return SGknl_add_bin_term(kernel, scrutinee, branch, SYMGAME_TERM_DECOPAIR);
    }
    case SYMGAME_TERM_BRANCH: {
      REFER(const Term) left = r_term->value.branch.left;
      REFER(const Term) right = r_term->value.branch.right;
      left = SGknl_subst(kernel, left, index, sub_term);
      right = SGknl_subst(kernel, right, index, sub_term);
      return SGknl_add_bin_term(kernel, left, right, SYMGAME_TERM_BRANCH);
    }
    default: { return nullptr; }
  }
}

REFER(const Term) SGknl_whnf(const SGknl *kernel, REFER(const Term) term) {
  while (true) {
    if (is_universe(term)) { return term; }
    REFER(const Term) const r_term = Array_virt2real(kernel->term_array, term);
    if (!r_term) { return nullptr; }
    switch (r_term->tag) {
      case SYMGAME_TERM_UNIVERSE: { return nullptr; }
      case SYMGAME_TERM_CONST: { return term; }
      case SYMGAME_TERM_VARIABLE: { return term; }
      case SYMGAME_TERM_TYPE: { return term; }
      case SYMGAME_TERM_LAMBDA: { return term; }
      case SYMGAME_TERM_APPLY: {
        REFER(const Term) func = r_term->value.appl.func;
        REFER(const Term) arg = r_term->value.appl.arg;
        const Term *r_func = Array_virt2real(kernel->term_array, func);
        if (r_func->tag == SYMGAME_TERM_LAMBDA) {
          REFER(const Term) body = r_func->value.func.body;
          REFER(const Term) param = r_func->value.func.param;
          const uint64_t index = param->value.var.index;
          term = SGknl_subst(kernel, body, index, arg);
          continue;
        }
        return term;
      }
      case SYMGAME_TERM_PAIR: { return term; }
      case SYMGAME_TERM_COPAIR_LINJ: { return term; }
      case SYMGAME_TERM_COPAIR_RINJ: { return term; }
      case SYMGAME_TERM_DEPAIR: {
        REFER(const Term) pair = r_term->value.depair.pair;
        REFER(const Term) member = r_term->value.depair.member;
        const Term *r_pair = Array_virt2real(kernel->term_array, pair);
        if (r_pair->tag == SYMGAME_TERM_PAIR) {
          if (member) {
            term = r_pair->value.pair.left;
          } else {
            term = r_pair->value.pair.right;
          }
          continue;
        }
        return term;
      }
      case SYMGAME_TERM_DECOPAIR: {
        REFER(const Term) scrutinee = r_term->value.decopair.scrutinee;
        REFER(const Term) branch = r_term->value.decopair.branch;
        const Term *r_scru = Array_virt2real(kernel->term_array, scrutinee);
        if (r_scru->tag == SYMGAME_TERM_COPAIR_LINJ || r_scru->tag == SYMGAME_TERM_COPAIR_RINJ) {
          REFER(const Term) scru_type = r_scru->type;
          const Term *r_scru_type = Array_virt2real(kernel->term_array, scru_type);
          if (r_scru_type->tag == SYMGAME_TERM_TYPE
          && r_scru_type->value.type.kind == SYMGAME_TYPE_COPRODUCT) {
            const Term *r_branch = Array_virt2real(kernel->term_array, branch);
            if (r_scru) {
              term = r_branch->value.branch.left;
            } else {
              term = r_branch->value.branch.right;
            }
            continue;
          }
        }
        return term;
      }
      case SYMGAME_TERM_BRANCH: { return term; }
      default: { return nullptr; }
    }
  }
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
