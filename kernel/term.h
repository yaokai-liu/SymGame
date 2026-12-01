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
 * Filename: term.h
 * Creator: Yaokai Liu
 * Create Date: 2026-11-26
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#ifndef SYMGAME_TERM_H
#define SYMGAME_TERM_H
#include <extint.h>
#include <SymGame/kernel.h>

typedef struct {
  Term * param;
  Term *result;
} FuncTypeTerm;

typedef struct {
  Term * left;
  Term *right;
} PairTypeTerm, CoprodTypeTerm;

typedef struct {
  Term *left;
  Term *right;
  Term *habitat;
} PathTypeTerm;

typedef union TypeRecord {
  FuncTypeTerm func;
  PairTypeTerm pair;
  CoprodTypeTerm  coprod;
  PathTypeTerm    path;
} TypeRecord;

typedef struct TypeTerm {
  TypeRecord *record;
  size_t level: 52;
  uint16_t kind: 12;
} TypeTerm;

typedef struct {
  Term *left;
  Term *right;
} PairTerm;

typedef struct {
  Term *left;
  Term *right;
} CopairTerm;

typedef struct {
  Term *param;
  Term *body;
} LambdaTerm;

typedef struct {
  Term *func;
  Term *arg;
} ApplyTerm;

typedef struct {
  const uint64_t index;
  const uint64_t level_desc;
} ConstTerm;

typedef struct VariableTerm {
  const uint64_t index;
  const uint64_t level;
} VariableTerm;

typedef struct Term {
  union {
    TypeTerm     type;
    LambdaTerm   lamb;
    ApplyTerm    appl;
    ConstTerm    cst;
    VariableTerm var;
  } value;
  REFER(Term) type;
  uint32_t tag;
} Term;

#endif //SYMGAME_TERM_H
