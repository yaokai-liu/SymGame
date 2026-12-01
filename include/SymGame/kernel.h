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
#include <SymGame/enum.h>
typedef struct Term Term;
typedef struct TypeTerm TypeTerm;
typedef struct VariableTerm VariableTerm;

typedef struct SymGameKernelErrorInfo {
  uint32_t code;
  uint32_t state;
} SymGameKernelErrorInfo, SGknlErrInfo;

typedef struct SymGameKernel SymGameKernel, SGknl;

SGknl *SGknl_new(const Allocator *allocator);

bool SGknl_check_universe(SGknl *kernel, TypeTerm *type);


#endif //SYMGAME_KERNEL_H
