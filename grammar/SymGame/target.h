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
#include <Aldas/array.h>

typedef const char Namespace;
typedef struct Declaration Declaration, Definition, InductiveDefinition, Theorem, Sentence;
typedef Declaration Parameter, Intrometer, Polymeter;

typedef struct PropRefine PropRefine;
typedef struct PropRewritten PropRewritten;
typedef struct TermParamApplication TermParamApplication;
typedef Array Sentences;
typedef Array InductiveSentences;
typedef Array DeductiveCases;
typedef Array Proof;
typedef struct ProofSentence ProofSentence;
typedef struct InductiveSentence InductiveBranch, InductiveAxiom;
typedef const Term InductiveConstructor;
typedef const Term Argument;
typedef const Term ReflTerm;
typedef const Term TermApplication;
typedef const Term LambdaFunction;
typedef const Term TermBody;
typedef const Term TermAtom;
typedef const Term PathApplication;
typedef const Term TermIntro, TermIntroBin;
typedef const Term PairCompose;
typedef const Term CopairCompose;
typedef const Term PairDecompose;
typedef const Term CopairDecompose;
typedef const Term Deductive;
typedef const Term DeductiveCase;
typedef const Term InductiveInduction;
typedef const Term InductiveRecursion;

typedef const Term Type;
typedef Type PathType;
typedef Type ProductType;
typedef Type TypeApplication;
typedef Type DependentPairType;
typedef Type DependentFunctionType;
typedef Type CoproductType;
typedef Type FunctionType;
typedef Type TypeAtom;
typedef Type TypeIntro;
typedef Type PolyType;

typedef struct Declaration {
  REFER(const char) ident;
  REFER(const Term) var;
  REFER(const Type) type;
} Declaration;

#endif //SYMGAME_TARGET_H
