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
  AVLTree *type_trees[SYMGAME_TYPE_COPRODUCT - SYMGAME_TYPE_DEP_FUNC + 1];
  AVLTree *path_type_tree;
  AVLTree *var_type_tree;
  AVLTree *bin_term_trees[SYMGAME_TERM_BRANCH - SYMGAME_TERM_PAIR + 1];
  AVLTree *cst_term_tree;
  AVLTree *var_term_tree;
} SymGameKernel, SGknl;

#define SYMGAME_UNIVERSE_LEVEL_WIDTH  52
#define SYMGAME_UNIVERSE_LEVEL_MAX    (((size_t)1 << SYMGAME_UNIVERSE_LEVEL_WIDTH) - 1)
#define SYMGAME_UNIVERSE_MASK         ~SYMGAME_UNIVERSE_LEVEL_MAX
#define SYMGAME_UNIVERSE_LEVEL_MASK   SYMGAME_UNIVERSE_LEVEL_MAX

#define SYMGAME_MEMBER_VALUE_WIDTH  52
#define SYMGAME_MEMBER_VALUE_MAX    (((size_t)1 << SYMGAME_MEMBER_VALUE_WIDTH) - 1)
#define SYMGAME_MEMBER_MASK         ~SYMGAME_MEMBER_VALUE_MAX
#define SYMGAME_MEMBER_VALUE_MASK   SYMGAME_MEMBER_VALUE_MAX
#define SYMGAME_MEMBER_LEFT  true
#define SYMGAME_MEMBER_RIGHT false

static REFER(const Term) universe_term(const uint64_t level) {
  return (REFER(const Term))((size_t)SYMGAME_TERM_UNIVERSE << SYMGAME_UNIVERSE_LEVEL_WIDTH | level);
}

static bool is_universe(REFER(const Term) term) {
  return ((uintptr_t)term & SYMGAME_UNIVERSE_MASK) >> SYMGAME_UNIVERSE_LEVEL_WIDTH == SYMGAME_TERM_UNIVERSE;
}

static uint64_t universe_level(REFER(const Term) term) {
  return ((size_t)term & SYMGAME_UNIVERSE_LEVEL_MASK);
}


static bool is_left_member(REFER(const Term) term) {
  return ((size_t)term & SYMGAME_MEMBER_VALUE_MASK) == SYMGAME_MEMBER_LEFT;
}

static bool is_left_injection(REFER(const Term) term) {
  return ((size_t)term & SYMGAME_MEMBER_VALUE_MASK) == SYMGAME_MEMBER_LEFT;
}

SGknl *SGknl_new(const Allocator *allocator) {
  SGknl *kernel = allocator->calloc(1, sizeof(SGknl));
  kernel->allocator = allocator;
  kernel->term_array = Array_new(sizeof(Term), SYMGAME_CTR_TERM_ARRAY, allocator);
  kernel->type_record_array = Array_new(sizeof(TypeRecord), SYMGAME_CTR_TYPE_ARRAY, allocator);
  for (size_t i = SYMGAME_TYPE_DEP_FUNC; i <= SYMGAME_TYPE_COPRODUCT; i++) {
    kernel->type_trees[i] = AVLTree_new(allocator, nullptr);
  }
  for (size_t i = SYMGAME_TERM_PAIR; i <= SYMGAME_TERM_BRANCH; i++) {
    kernel->bin_term_trees[i] = AVLTree_new(allocator, nullptr);
  }
  kernel->path_type_tree = AVLTree_new(allocator, nullptr);
  kernel->cst_term_tree = AVLTree_new(allocator, nullptr);
  kernel->var_term_tree = AVLTree_new(allocator, nullptr);
  return kernel;
}

inline bool SGknl_check_universe(const SGknl *, REFER(const Term) type) {
  return is_universe(type);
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

REFER(const Term) SGknl_add_type_var(const SGknl *kernel, REFER(const Term) var) {
  AVLTree *top_tree = kernel->var_type_tree;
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

REFER(const Term) SGknl_add_normal_type(const SGknl *kernel, REFER(const Term) arg1, REFER(const Term) arg2, const uint32_t kind) {
  if (kind < SYMGAME_TYPE_DEP_FUNC || kind > SYMGAME_TYPE_COPRODUCT) { return nullptr; }
  AVLTree *top_tree = kernel->type_trees[kind - SYMGAME_TYPE_DEP_FUNC];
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
      case SYMGAME_TYPE_DEP_FUNC:{ record.func = (FuncTypeTerm){ .param = arg1, .result = arg2 }; break; }
      case SYMGAME_TYPE_DEP_PAIR:
      case SYMGAME_TYPE_COPRODUCT: { record.coprod = (CoprodTypeTerm){ .left = arg1, .right = arg2 }; break; }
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

REFER(const Term) SGknl_add_path_type(const SGknl *kernel, REFER(const Term) left, REFER(const Term) right, REFER(const Term) habitat) {
  AVLTree *top_tree = kernel->path_type_tree;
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
    const TypeRecord record = {.pair = { .left = left, .right = right }};
    Array_append(kernel->type_record_array, &record, 1);
    REFER(TypeRecord) v_record = Array_last_virt(kernel->type_record_array);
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
    AVLTree *top_tree = kernel->var_term_tree;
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

REFER(const Term) SGknl_add_var_term(const SGknl *kernel, uint64_t index, uint64_t level, REFER(const Term) type) {
  AVLTree *top_tree = kernel->var_term_tree;
  AVLTree* sub_tree = AVLTree_get(top_tree, index);
  if (!sub_tree) {
    sub_tree = AVLTree_new(kernel->allocator, nullptr);
    AVLTree_set(top_tree, index, sub_tree);
  }
  REFER(const Term) v_term = AVLTree_get(sub_tree, level);
  if (!v_term) {
    const Term term = {
      .value.var = {.index = index, .level = level },
      .type = type, .tag = SYMGAME_TERM_VARIABLE
    };
    Array_append(kernel->term_array, &term, 1);
    v_term = Array_last_virt(kernel->term_array);
    AVLTree_set(sub_tree, level, (void *)v_term);
  }
  return v_term;
}

REFER(const Term) SGknl_add_bin_term(const SGknl *kernel, REFER(const Term) arg1, REFER(const Term) arg2, const uint32_t tag) {
  if (tag < SYMGAME_TERM_PAIR || tag > SYMGAME_TERM_APPLY) { return nullptr; }
  AVLTree *top_tree = kernel->path_type_tree;
  AVLTree* sub_tree = AVLTree_get(top_tree, (uint64_t)arg1);
  if (!sub_tree) {
    sub_tree = AVLTree_new(kernel->allocator, nullptr);
    AVLTree_set(top_tree, (uint64_t)arg1, sub_tree);
  }
  REFER(const Term) v_term = AVLTree_get(sub_tree, (uint64_t)arg2);
  if (!v_term) {
    const Term * r_left = Array_virt2real(kernel->term_array, arg1);
    const Term * r_right = Array_virt2real(kernel->term_array, arg2);
    REFER(const Term) term_type = nullptr;
    switch (tag) {
      case SYMGAME_TERM_PAIR: {
        term_type = SGknl_add_normal_type(kernel, r_left, r_right->type, SYMGAME_TYPE_DEP_PAIR);
        break;
      }
      case SYMGAME_TERM_COPAIR: {
        term_type = SGknl_add_normal_type(kernel, r_left->type, r_right->type, SYMGAME_TYPE_COPRODUCT);
        break;
      }
      case SYMGAME_TERM_LAMBDA: {
        term_type = SGknl_add_normal_type(kernel, r_left, r_right->type, SYMGAME_TYPE_DEP_FUNC);
        break;
      }
      case SYMGAME_TERM_APPLY: {
        // TODO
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
      case SYMGAME_TERM_CONDITION: {
        // TODO
        break;
      }
      case SYMGAME_TERM_BRANCH: {
        // TODO
        break;
      }
      default: { return nullptr; }
    }

    const Term term = {
      .value.pair = {.left = arg1, .right = arg2 },
      .type = term_type, .tag = tag
    };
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
          return SGknl_add_normal_type(kernel, param, result, SYMGAME_TYPE_DEP_FUNC);
        }
        case SYMGAME_TYPE_DEP_PAIR: {
          REFER(const Term) left = record->pair.left;
          REFER(const Term) right = record->pair.right;
          left = SGknl_subst(kernel, left, index, sub_term);
          right = SGknl_subst(kernel, right, index, sub_term);
          return SGknl_add_normal_type(kernel, left, right, SYMGAME_TYPE_DEP_PAIR);
        }
        case SYMGAME_TYPE_COPRODUCT: {
          REFER(const Term) left = record->coprod.left;
          REFER(const Term) right = record->coprod.right;
          left = SGknl_subst(kernel, left, index, sub_term);
          right = SGknl_subst(kernel, right, index, sub_term);
          return SGknl_add_normal_type(kernel, left, right, SYMGAME_TYPE_COPRODUCT);
        }
        case SYMGAME_TYPE_PATH: {
          REFER(const Term) left = record->path.left;
          REFER(const Term) right = record->path.right;
          REFER(const Term) habitat = record->path.habitat;
          left = SGknl_subst(kernel, left, index, sub_term);
          right = SGknl_subst(kernel, right, index, sub_term);
          habitat = SGknl_subst(kernel, habitat, index, sub_term);
          return SGknl_add_path_type(kernel, left, right, habitat);
        }
        case SYMGAME_TYPE_EMPTY:
        case SYMGAME_TYPE_UNIT:
        case SYMGAME_TYPE_UNIVERSE:
        case SYMGAME_TYPE_TYPE_VAR: {
          if (r_term->value.var.index == index) { return sub_term; }
          return term;
        }
        default: { return nullptr; }
      }
    }
    case SYMGAME_TERM_LAMBDA: {
      REFER(const Term) param = r_term->value.lamb.param;
      REFER(const Term) body = r_term->value.lamb.body;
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
    case SYMGAME_TERM_COPAIR: {
      REFER(const Term) left = r_term->value.copair.left;
      REFER(const Term) right = r_term->value.copair.right;
      left = SGknl_subst(kernel, left, index, sub_term);
      right = SGknl_subst(kernel, right, index, sub_term);
      return SGknl_add_bin_term(kernel, left, right, SYMGAME_TERM_COPAIR);
    }
    case SYMGAME_TERM_DEPAIR: {
      REFER(const Term) pair = r_term->value.depair.pair;
      REFER(const Term) member = r_term->value.depair.member;
      pair = SGknl_subst(kernel, pair, index, sub_term);
      member = SGknl_subst(kernel, member, index, sub_term);
      return SGknl_add_bin_term(kernel, pair, member, SYMGAME_TERM_DEPAIR);
    }
    case SYMGAME_TERM_DECOPAIR: {
      REFER(const Term) condition = r_term->value.decopair.condition;
      REFER(const Term) branch = r_term->value.decopair.branch;
      condition = SGknl_subst(kernel, condition, index, sub_term);
      branch = SGknl_subst(kernel, branch, index, sub_term);
      return SGknl_add_bin_term(kernel, condition, branch, SYMGAME_TERM_DECOPAIR);
    }
    case SYMGAME_TERM_CONDITION: {
      REFER(const Term) pattern = r_term->value.cond.scrutinee;
      REFER(const Term) type = r_term->value.cond.type;
      pattern = SGknl_subst(kernel, pattern, index, sub_term);
      type = SGknl_subst(kernel, type, index, sub_term);
      return SGknl_add_bin_term(kernel, pattern, type, SYMGAME_TERM_CONDITION);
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
          REFER(const Term) body = r_func->value.lamb.body;
          REFER(const Term) param = r_func->value.lamb.param;
          const uint64_t index = param->value.var.index;
          term = SGknl_subst(kernel, body, index, arg);
          continue;
        }
        return term;
      }
      case SYMGAME_TERM_PAIR: { return term; }
      case SYMGAME_TERM_COPAIR: { return term; }
      case SYMGAME_TERM_DEPAIR: {
        REFER(const Term) pair = r_term->value.depair.pair;
        REFER(const Term) member = r_term->value.depair.member;
        const Term *r_pair = Array_virt2real(kernel->term_array, pair);
        if (r_pair->tag == SYMGAME_TERM_PAIR) {
          if (is_left_member(member)) {
            term = r_pair->value.pair.left;
          } else {
            term = r_pair->value.pair.right;
          }
          continue;
        }
        return term;
      }
      case SYMGAME_TERM_DECOPAIR: {
        REFER(const Term) condition = r_term->value.decopair.condition;
        REFER(const Term) branch = r_term->value.decopair.branch;
        const Term *r_cond = Array_virt2real(kernel->term_array, condition);
        REFER(const Term) scrutinee = r_cond->value.cond.scrutinee;
        const Term *r_scru = Array_virt2real(kernel->term_array, scrutinee);
        if (r_scru->tag == SYMGAME_TERM_COPAIR) {
          REFER(const Term) scru_type = r_scru->type;
          const Term *r_scru_type = Array_virt2real(kernel->term_array, scru_type);
          if (r_scru_type->tag == SYMGAME_TERM_TYPE
          && r_scru_type->value.type.kind == SYMGAME_TYPE_COPRODUCT) {
            const Term *r_branch = Array_virt2real(kernel->term_array, branch);
            if (is_left_injection(r_scru)) {
              term = r_branch->value.branch.left;
            } else {
              term = r_branch->value.branch.right;
            }
            continue;
          }
        }
        return term;
      }
      case SYMGAME_TERM_CONDITION: { return term; }
      case SYMGAME_TERM_BRANCH: { return term; }
      default: { return nullptr; }
    }
  }
}

