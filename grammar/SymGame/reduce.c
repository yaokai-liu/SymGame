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
 * Module Name: grammar/SymGame
 * Filename: reduce.c
 * Creator: Yaokai Liu
 * Create Date: 2026-11-30
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/
#include "SymGame/context.h"
#include "generated/SymGame/rules.gen.h"

Argument * SymGame_Argument_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[1].value;
}

CopairCompose * SymGame_CopairCompose_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *allocator) {
  CopairCompose *copair = allocator->calloc(1, sizeof(CopairCompose));
  copair->first = argv[2].value;
  copair->second = argv[4].value;
  return copair;
}

CopairDecompose * SymGame_CopairDecompose_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *allocator) {
  CopairDecompose *decompose = allocator->calloc(1, sizeof(CopairDecompose));
  decompose->term = argv[2].value;
  decompose->type = argv[4].value;
  decompose->res_if = argv[6].value;
  decompose->res_else = argv[8].value;
  return decompose;
}

CopairDecompose * SymGame_CopairDecompose_1 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *allocator) {
  CopairDecompose *decompose = allocator->calloc(1, sizeof(CopairDecompose));
  decompose->term = argv[2].value;
  decompose->type = argv[4].value;
  decompose->res_if = argv[6].value;
  decompose->res_else = argv[8].value;
  return decompose;
}

CoproductType * SymGame_CoproductType_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

Declaration * SymGame_Declaration_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *allocator) {
  Declaration *declaration = allocator->calloc(1, sizeof(Declaration));
  declaration->ident = argv[0].value;
  declaration->type = argv[2].value;
  return declaration;
}

Definition * SymGame_Definition_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

Definition * SymGame_Definition_1 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

DependentFunctionType * SymGame_DependentFunctionType_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

DependentPairType * SymGame_DependentPairType_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

FunctionType * SymGame_FunctionType_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

LambdaFunction * SymGame_LambdaFunction_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

LambdaFunction * SymGame_LambdaFunction_1 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

PairCompose * SymGame_PairCompose_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

PairDecompose * SymGame_PairDecompose_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

Parameter * SymGame_Parameter_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *allocator) {
  Declaration *declaration = argv[1].value;
  Parameter *parameter = nullptr;
  if (SGknl_check_universe(context->kernel, declaration->type)) {

  } else {

  }
  allocator->free(declaration);
  return parameter;
}

PathApplication * SymGame_PathApplication_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

PathType * SymGame_PathType_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

ProductType * SymGame_ProductType_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

ReflTerm * SymGame_ReflTerm_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

Sentence * SymGame_Sentence_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

Sentence * SymGame_Sentence_1 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

Sentence * SymGame_Sentence_EXT (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

Term * SymGame_Term_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

Term * SymGame_Term_1 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

Term * SymGame_Term_2 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

Term * SymGame_Term_3 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

Term * SymGame_Term_4 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

Term * SymGame_Term_5 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

TermApplication * SymGame_TermApplication_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

TermAtom * SymGame_TermAtom_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

TermAtom * SymGame_TermAtom_1 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

TermAtom * SymGame_TermAtom_2 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

TermAtom * SymGame_TermAtom_3 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

TermBody * SymGame_TermBody_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

TermIntro * SymGame_TermIntro_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

TermIntro * SymGame_TermIntro_1 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

TermIntro * SymGame_TermIntro_2 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

TermIntro * SymGame_TermIntro_3 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

Type * SymGame_Type_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

Type * SymGame_Type_1 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

Type * SymGame_Type_2 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

Type * SymGame_Type_3 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

Type * SymGame_Type_4 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

Type * SymGame_Type_5 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

Type * SymGame_Type_6 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

TypeApplication * SymGame_TypeApplication_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

TypeAtom * SymGame_TypeAtom_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

TypeAtom * SymGame_TypeAtom_1 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

TypeAtom * SymGame_TypeAtom_2 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

TypeIntro * SymGame_TypeIntro_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

TypeIntro * SymGame_TypeIntro_1 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

