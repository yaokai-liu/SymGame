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
 * Filename: target.h
 * Creator: Yaokai Liu
 * Create Date: 2026-11-29
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#ifndef SYMGAME_TARGET_H
#define SYMGAME_TARGET_H
#include "token.h"
#include "term.h"

typedef struct CopairDecompose CopairDecompose;
typedef struct Term Term;
typedef Term Argument;
typedef struct Sentence Sentence;
typedef struct ReflTerm ReflTerm;
typedef struct TermApplication TermApplication;
typedef struct LambdaFunction LambdaFunction;
typedef struct TermBody TermBody;
typedef struct PairDecompose PairDecompose;
typedef struct TermAtom TermAtom;
typedef struct PathApplication PathApplication;
typedef struct CopairCompose CopairCompose, PairCompose;
typedef struct Definition Definition;
typedef struct TypeIntro TypeIntro;
typedef struct Declaration Declaration;
typedef Term Parameter;
typedef TypeTerm Type;
typedef Type PathType;
typedef Type ProductType;
typedef Type TypeApplication;
typedef Type DependentPairType;
typedef Type DependentFunctionType;
typedef Type CoproductType;
typedef Type FunctionType;
typedef Type TermIntro;
typedef Type TypeAtom;

typedef struct CopairDecompose {
  Term *term;
  Type *type;
  Term *res_if;
  Term *res_else;
} CopairDecompose;

typedef struct Sentence {

} Sentence;

typedef struct ReflTerm {

} ReflTerm;

typedef struct TermApplication {

} TermApplication;

typedef struct LambdaFunction {

} LambdaFunction;

typedef struct TermBody {

} TermBody;

typedef struct PairDecompose {

} PairDecompose;

typedef struct TermAtom {

} TermAtom;

typedef struct PathApplication {

} PathApplication;

typedef struct CopairCompose {
  Term *first;
  Term *second;
} CopairCompose, PairCompose;

typedef struct Definition {

} Definition;

typedef struct TypeIntro {

} TypeIntro;

typedef struct Declaration {
  Identifier * ident;
  Type *       type;
} Declaration;


#endif //SYMGAME_TARGET_H
