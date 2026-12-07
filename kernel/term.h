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
#include <allocator.h>
#include "SymGame/enum.h"
typedef struct Term Term;
typedef struct ApplyTypeTerm ApplyTypeTerm;
typedef struct FuncTypeTerm FuncTypeTerm;
typedef struct PairTypeTerm PairTypeTerm, CoprodTypeTerm;
typedef struct PathTypeTerm PathTypeTerm;
typedef struct TypeVarTerm TypeVarTerm;
typedef union TypeRecord TypeRecord;
typedef struct TypeTerm TypeTerm;
typedef struct PairTerm PairTerm;
typedef struct CopairTerm CopairTerm;
typedef struct DePairTerm DePairTerm;
typedef struct BranchTerm BranchTerm;
typedef struct DeCopairTerm DeCopairTerm;
typedef struct LambdaTerm LambdaTerm;
typedef struct ApplyTerm ApplyTerm;
typedef struct ConstTerm ConstTerm;
typedef struct VariableTerm VariableTerm;

typedef struct ApplyTypeTerm {
  REFER(const Term) dep;
  REFER(const Term) arg;
} ApplyTypeTerm;

typedef struct FuncTypeTerm {
  REFER(const Term) param;
  REFER(const Term) result;
} FuncTypeTerm;

typedef struct PairTypeTerm {
  REFER(const Term) left;
  REFER(const Term) right;
} PairTypeTerm, CoprodTypeTerm;

typedef struct PathTypeTerm {
  REFER(const PairTerm) pair;
  REFER(const Term)     habitat;
} PathTypeTerm;

typedef struct TypeVarTerm {
  REFER(const Term) target;
} TypeVarTerm;

typedef struct PairTerm {
  REFER(const Term) left;
  REFER(const Term) right;
} PairTerm;

typedef struct CopairTerm {
  REFER(const Term) term;
  REFER(const Term) type;
} CopairTerm;

typedef struct DePairTerm {
  REFER(const Term) pair;
  REFER(const Term) member;
} DePairTerm;

typedef struct BranchTerm {
  REFER(const Term) left;
  REFER(const Term) right;
} BranchTerm;

typedef struct DeCopairTerm {
  REFER(const Term) scrutinee;
  REFER(const Term) branch;
} DeCopairTerm;

typedef struct LambdaTerm {
  REFER(const Term) param;
  REFER(const Term) body;
} LambdaTerm;

typedef struct ApplyTerm {
  REFER(const Term) func;
  REFER(const Term) arg;
} ApplyTerm;

typedef struct ConstTerm {
  const uint64_t index;
  const uint64_t level_desc;
} ConstTerm;

typedef struct VariableTerm {
  uint64_t index;
  uint64_t level;
} VariableTerm;

typedef union TypeRecord {
  ApplyTypeTerm   appl;
  CoprodTypeTerm  coprod;
  FuncTypeTerm    func;
  PairTypeTerm    pair;
  PathTypeTerm    path;
  TypeVarTerm     var;
} TypeRecord;

typedef struct TypeTerm {
  REFER(const TypeRecord) record;
  size_t level: 52;
  SymGame_type_enum kind: 12;
} TypeTerm;

typedef struct Term {
  union {
    TypeTerm          type;
    LambdaTerm        func;
    PairTerm          pair;
    CopairTerm        copair;
    DePairTerm        depair;
    DeCopairTerm      decopair;
    BranchTerm        branch;
    ApplyTerm         appl;
    ConstTerm         cst;
    VariableTerm      var;
  } value;
  REFER(const Term) type;
  uint64_t  formid;
  SymGame_term_enum tag;
} Term;

#endif //SYMGAME_TERM_H
