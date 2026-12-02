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
  REFER(const Term) param;
  REFER(const Term) result;
} FuncTypeTerm;

typedef struct {
  REFER(const Term) left;
  REFER(const Term) right;
} PairTypeTerm, CoprodTypeTerm;

typedef struct {
  REFER(const Term) left;
  REFER(const Term) right;
  REFER(const Term) habitat;
} PathTypeTerm;

typedef struct {
  REFER(const Term) target;
} TypeVarTerm;

typedef union TypeRecord {
  FuncTypeTerm    func;
  PairTypeTerm    pair;
  CoprodTypeTerm  coprod;
  PathTypeTerm    path;
  TypeVarTerm     var;
} TypeRecord;

typedef struct TypeTerm {
  REFER(const TypeRecord) record;
  size_t level: 52;
  uint16_t kind: 12;
} TypeTerm;

typedef struct {
  REFER(const Term) left;
  REFER(const Term) right;
} PairTerm;

typedef struct {
  REFER(const Term) left;
  REFER(const Term) right;
} CopairTerm;

typedef struct {
  REFER(const Term) pair;
  REFER(const Term) member;
} DePairTerm;

typedef struct ConditionTerm {
  REFER(const Term) scrutinee;
  REFER(const Term) type;
} ConditionTerm;

typedef struct BranchTerm {
  REFER(const Term) left;
  REFER(const Term) right;
} BranchTerm;

typedef struct {
  REFER(const Term) condition;
  REFER(const Term) branch;
} DeCopairTerm;

typedef struct {
  REFER(const Term) param;
  REFER(const Term) body;
} LambdaTerm;

typedef struct {
  REFER(const Term) func;
  REFER(const Term) arg;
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
    TypeTerm          type;
    LambdaTerm        lamb;
    PairTerm          pair;
    CopairTerm        copair;
    DePairTerm        depair;
    DeCopairTerm      decopair;
    ConditionTerm     cond;
    BranchTerm        branch;
    ApplyTerm         appl;
    ConstTerm         cst;
    VariableTerm      var;
  } value;
  REFER(const Term) type;
  uint32_t tag;
} Term;

#endif //SYMGAME_TERM_H
