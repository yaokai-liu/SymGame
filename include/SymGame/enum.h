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
 * Filename: enum.h
 * Creator: Yaokai Liu
 * Create Date: 2026-12-01
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#ifndef SYMGAME_ENUM_H
#define SYMGAME_ENUM_H
#include <stdint.h>

enum SymGameKernelErrorCode : uint32_t {
  SYMGAME_SUCCESS = 0,
  SYMGAME_ERROR_UNKNOWN_TERM_TYPE,
  SYMGAME_ERROR_KERNEL_ASSERT_TYPE,
  SYMGAME_ERROR_UNRECOGNIZED_SYMBOL,
  SYMGAME_ERROR_UNEXPECTED_TOKEN,
};

enum SYMGAME_CONTAINER_ID: size_t {
  SYMGAME_CTR_NONE = 0,
  SYMGAME_CTR_PATTERN_TRIE,
  SYMGAME_CTR_PATTERN_ARRAY,
  SYMGAME_CTR_TERMINAL_ARRAY,
  SYMGAME_CTR_IDENT_ARRAY,
  SYMGAME_CTR_TERM_ARRAY,
  SYMGAME_CTR_TYPE_ARRAY,
  SYMGAME_CTR_VAR_ARRAY,
  SYMGAME_CTR_SENTENCE_ARRAY,
  SYMGAME_CTR_UNIVERSE,
};

typedef enum SYMGAME_BASIC_TERM_ENUM : uint16_t {
  SYMGAME_TERM_NONE,

  SYMGAME_TERM_PAIR,
  SYMGAME_TERM_LAMBDA,
  SYMGAME_TERM_APPLY,
  SYMGAME_TERM_DEPAIR,
  SYMGAME_TERM_DECOPAIR,
  SYMGAME_TERM_BRANCH,
  SYMGAME_TERM_PATH_APPLY,
  SYMGAME_TERM_VARIABLE,
  SYMGAME_TERM_COPAIR_LINJ,
  SYMGAME_TERM_COPAIR_RINJ,

  SYMGAME_BASIC_TERM_COUNT,
  SYMGAME_TERM_UNIVERSE,
  SYMGAME_TERM_PARAMETER,
  SYMGAME_TERM_CONST,
  SYMGAME_TERM_TYPE,
} SymGame_term_enum;

typedef enum SYMGAM_BASIC_TYPE_KIND: uint16_t {
  SYMGAME_TYPE_BAD_TYPE = 0,

  SYMGAME_TYPE_PATH,
  SYMGAME_TYPE_DEP_FUNC,
  SYMGAME_TYPE_DEP_PAIR,
  SYMGAME_TYPE_COPRODUCT,
  SYMGAME_TYPE_TYPE_VAR,

  SYMGAME_BASIC_TYPE_COUNT,
  SYMGAME_TYPE_UNIVERSE,
} SymGame_type_enum;

#endif //SYMGAME_ENUM_H
