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
 * Module Name: include/SymGame
 * Filename: kernel.h
 * Creator: Yaokai Liu
 * Create Date: 2026-11-29
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#ifndef SYMGAME_KERNEL_H
#define SYMGAME_KERNEL_H
#include <allocator.h>
#include <stdint.h>
#include <term.h>

typedef struct SymGameKernelErrorInfo {
  uint32_t code;
  uint32_t state;
} SymGameKernelErrorInfo, SGknlErrInfo;

typedef struct SymGameKernel SymGameKernel, SGknl;

SGknl *SGknl_new(const Allocator *allocator);

REFER(const Term) SGknl_find_param(const SGknl *kernel, REFER(const Term) v_type, const uint64_t level);
REFER(const Term) SGknl_find_variable(const SGknl *kernel, REFER(const Term) v_type, const uint64_t index);

REFER(const Term) SGknl_find_dep_func_type(const SGknl *kernel, REFER(const Term) param_type, REFER(const Term) result_type);
REFER(const Term) SGknl_find_dep_pair_type(const SGknl *kernel, REFER(const Term) left_type, REFER(const Term) right_type);
REFER(const Term) SGknl_find_coproduct_type(const SGknl *kernel, REFER(const Term) left_type, REFER(const Term) right_type);

REFER(const Term) SGknl_find_lambda_func(const SGknl *kernel, REFER(const Term) param, REFER(const Term) body);
REFER(const Term) SGknl_find_pair(const SGknl *kernel, REFER(const Term) left, REFER(const Term) right);
REFER(const Term) SGknl_find_copair_inl(const SGknl *kernel, REFER(const Term) left, REFER(const Term) right_type);
REFER(const Term) SGknl_find_copair_inr(const SGknl *kernel, REFER(const Term) left_type, REFER(const Term) right);

REFER(const Term) SGknl_add_param(const SGknl *kernel, REFER(const Term) v_type, const uint64_t level);
REFER(const Term) SGknl_add_variable(const SGknl *kernel, REFER(const Term) v_type, const uint64_t index);

REFER(const Term) SGknl_add_dep_func_type(const SGknl *kernel, REFER(const Term) param_type, REFER(const Term) result_type);
REFER(const Term) SGknl_add_dep_pair_type(const SGknl *kernel, REFER(const Term) left_type, REFER(const Term) right_type);
REFER(const Term) SGknl_add_coproduct_type(const SGknl *kernel, REFER(const Term) left_type, REFER(const Term) right_type);

REFER(const Term) SGknl_add_lambda_func(const SGknl *kernel, REFER(const Term) param, REFER(const Term) body);
REFER(const Term) SGknl_add_pair(const SGknl *kernel, REFER(const Term) left, REFER(const Term) right);
REFER(const Term) SGknl_add_copair_inl(const SGknl *kernel, REFER(const Term) left, REFER(const Term) right_type);
REFER(const Term) SGknl_add_copair_inr(const SGknl *kernel, REFER(const Term) left_type, REFER(const Term) right);
REFER(const Term) SGknl_add_depair(const SGknl *kernel, REFER(const Term) v_pair, const uint64_t member);
#define SYMGAME_MEMBER_LEFT  true
#define SYMGAME_MEMBER_RIGHT false

void SGknl_pop_last_term(const SGknl *kernel, Term *dest);

bool SGknl_check_type(const SGknl *kernel, REFER(const Term) term);
bool SGknl_is_type(const SGknl *kernel, REFER(const Term) term);
REFER(const Term) SGknl_get_term_type(const SGknl *kernel, REFER(const Term) term);
REFER(const Term) SGknl_subst(const SGknl *kernel, REFER(const Term) r_term, uint64_t index, REFER(const Term) sub_term);
REFER(const Term) SGknl_whnf(const SGknl *kernel, REFER(const Term) term);
REFER(const Term) universe_term(uint64_t level);
REFER(const Term) poly_universe_term(const uint64_t level);
// Always assume term is a universe. Or else behavior is undefined.
uint64_t universe_level(REFER(const Term) term);
bool is_universe(REFER(const Term) term);
bool is_poly_universe(REFER(const Term) term);

#ifdef DEBUG_PRINT
void SGknl_print(const SGknl *kernel, REFER(const Term) term);
#endif

#endif //SYMGAME_KERNEL_H
