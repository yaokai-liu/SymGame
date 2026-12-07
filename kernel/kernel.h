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

REFER(const Term) SGknl_add_param(const SGknl *kernel, REFER(const Term) v_type, uint64_t level);
void SGknl_pop_last_term(const SGknl *kernel, Term *dest);

bool SGknl_check_type(const SGknl *kernel, REFER(const Term) term);
bool SGknl_is_type(const SGknl *kernel, REFER(const Term) term);
REFER(const Term) SGknl_get_term_type(const SGknl *kernel, REFER(const Term) term);
REFER(const Term) SGknl_construct_type_var(const SGknl *kernel, REFER(const Term) var);
REFER(const Term) SGknl_construct_binal_type(const SGknl *kernel, REFER(const Term) arg1, REFER(const Term) arg2,  uint32_t kind);
REFER(const Term) SGknl_construct_path_type(const SGknl *kernel, REFER(const Term) left, REFER(const Term) right, REFER(const Term) habitat);
REFER(const Term) SGknl_add_single_term(const SGknl *kernel, uint64_t index, uint64_t level, uint32_t tag);
REFER(const Term) SGknl_add_var_term(const SGknl *kernel, uint64_t index, REFER(const Term) type);
REFER(const Term) SGknl_add_bin_term(const SGknl *kernel, REFER(const Term) arg1, REFER(const Term) arg2, uint32_t tag);
REFER(const Term) SGknl_subst(const SGknl *kernel, REFER(const Term) r_term, uint64_t index, REFER(const Term) sub_term);
REFER(const Term) SGknl_whnf(const SGknl *kernel, REFER(const Term) term);
REFER(const Term) universe_term(uint64_t level);
// Always assume term is a universe. Or else behavior is undefined.
uint64_t universe_level(REFER(const Term) term);
bool is_universe(REFER(const Term) term);

#ifdef DEBUG_PRINT
void SGknl_print(const SGknl *kernel, REFER(const Term) term);
#endif

#endif //SYMGAME_KERNEL_H
