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
#include "SymGame/enum.h"

Argument * SymGame_Argument_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[1].value;
}

CopairCompose * SymGame_CopairCompose_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Term) term = argv[1].value;
  REFER(const Type) type = argv[4].value;
  CopairDecompose* decompose = SGknl_add_bin_term(context->kernel,term, type, SYMGAME_TERM_COPAIR_LINJ);
  return decompose;
}

CopairCompose * SymGame_CopairCompose_1 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Term) term = argv[3].value;
  REFER(const Type) type = argv[1].value;
  CopairDecompose* decompose = SGknl_add_bin_term(context->kernel,term, type, SYMGAME_TERM_COPAIR_RINJ);
  return decompose;
}

CopairDecompose * SymGame_CopairDecompose_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Term) scrutinee = argv[0].value;
  REFER(const Term) res_if = argv[2].value;
  REFER(const Term) res_else = argv[4].value;
  REFER(const Term) branch = SGknl_add_bin_term(context->kernel,res_if, res_else, SYMGAME_TERM_BRANCH);
  CopairDecompose* decompose = SGknl_add_bin_term(context->kernel,scrutinee, branch, SYMGAME_TERM_BRANCH);
  return decompose;
}

CopairDecompose * SymGame_CopairDecompose_1 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Term) scrutinee = argv[0].value;
  REFER(const Term) res_if = argv[2].value;
  REFER(const Term) res_else = argv[4].value;
  REFER(const Term) branch = SGknl_add_bin_term(context->kernel,res_if, res_else, SYMGAME_TERM_BRANCH);
  CopairDecompose* decompose = SGknl_add_bin_term(context->kernel,scrutinee, branch, SYMGAME_TERM_BRANCH);
  return decompose;
}

CoproductType * SymGame_CoproductType_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  Type *left = argv[1].value;
  Type *right = argv[3].value;
  CoproductType *type = SGknl_construct_normal_type(context->kernel, left, right, SYMGAME_TYPE_COPRODUCT);
  return type;
}

Declaration * SymGame_Declaration_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *allocator) {
  REFER(const Identifier) ident = argv[0].value;
  REFER(const Type) type = argv[2].value;
  void *v_term;
  v_term = AVLTree_get(context->type_tree, (uint64_t)ident);
  if (v_term) {
    // TODO: multi-defined
    return nullptr;
  }
  v_term = AVLTree_get(context->var_tree, (uint64_t)ident);
  if (v_term) {
    // TODO: multi-defined
    return nullptr;
  }
  REFER(const Term) term = SGknl_add_var_term(context->kernel, context->var_count, type);
  if (SGknl_check_universe(context->kernel, type)) {
    REFER(const Term) v_type_var = SGknl_construct_type_var(context->kernel, term);
    AVLTree_set(context->type_tree, (uint64_t)ident, (void *)v_type_var);
  } else {
    AVLTree_set(context->var_tree, (uint64_t)ident, (void *)term);
  }
  context->var_count += 1;
  Declaration *declaration = allocator->calloc(1, sizeof(Declaration));
  declaration->ident = ident;
  declaration->type = type;
  return declaration;
}

Definition * SymGame_Definition_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  Parameter *param = argv[1].value;
  REFER(const Term) term = argv[2].value;

  REFER(const Term) term_type = SGknl_get_term_type(context->kernel, term);
  REFER(const Term) param_type = SGknl_get_term_type(context->kernel, param->type);
  if (term_type != param_type) {
    // TODO: TypeError
    return nullptr;
  }
  if (SGknl_check_universe(context->kernel, term_type)) {
    AVLTree_set(context->type_tree, (uint64_t)param->ident, (void *)term);
  } else {
    AVLTree_set(context->var_tree, (uint64_t)param->ident, (void *)term);
  }
  return param;
}

Definition * SymGame_Definition_1 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  Parameter *param = argv[1].value;

  AVLTree_set(context->type_tree, (uint64_t)param->ident, (void *)param->type);
  AVLTree_set(context->var_tree, (uint64_t)param->ident, nullptr);
  return param;
}

DependentFunctionType * SymGame_DependentFunctionType_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *allocator) {
  Parameter *param = argv[1].value;
  REFER(const Type) result = argv[3].value;
  REFER(const Term) term = SGknl_check_universe(context->kernel, param->type)
                         ? AVLTree_get(context->type_tree, (uint64_t)param->ident)
                         : AVLTree_get(context->var_tree, (uint64_t)param->ident);
  DependentFunctionType *type = SGknl_construct_normal_type(context->kernel, term, result, SYMGAME_TYPE_DEP_FUNC);
  allocator->free(param);
  return type;
}

DependentPairType * SymGame_DependentPairType_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *allocator) {
  Parameter *param = argv[1].value;
  REFER(const Type) right = argv[3].value;
  REFER(const Term) left = SGknl_check_universe(context->kernel, param->type)
                         ? AVLTree_get(context->type_tree, (uint64_t)param->ident)
                         : AVLTree_get(context->var_tree, (uint64_t)param->ident);
  DependentFunctionType *type = SGknl_construct_normal_type(context->kernel, left, right, SYMGAME_TYPE_DEP_PAIR);
  allocator->free(param);
  return type;
}

FunctionType * SymGame_FunctionType_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Type) param = argv[0].value;
  REFER(const Type) result = argv[2].value;
  DependentFunctionType *type = SGknl_construct_normal_type(context->kernel, param, result, SYMGAME_TYPE_DEP_FUNC);
  return type;
}

LambdaFunction * SymGame_LambdaFunction_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Term) param = argv[1].value;
  REFER(const Term) body = argv[2].value;
  LambdaFunction *func = SGknl_add_bin_term(context->kernel, param, body, SYMGAME_TERM_LAMBDA);
  return func;
}

LambdaFunction * SymGame_LambdaFunction_1 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Term) param = argv[1].value;
  REFER(const Term) body = argv[2].value;
  LambdaFunction *func = SGknl_add_bin_term(context->kernel, param, body, SYMGAME_TERM_LAMBDA);
  return func;
}

PairCompose * SymGame_PairCompose_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Term) left = argv[1].value;
  REFER(const Term) right = argv[3].value;
  PairCompose *pair = SGknl_add_bin_term(context->kernel, left, right, SYMGAME_TERM_PAIR);
  return pair;
}

PairDecompose * SymGame_PairDecompose_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Term) pair = argv[0].value;
  REFER(const Term) member = argv[2].value;
  // TODO: Type Check
  PairDecompose *depair = SGknl_add_bin_term(context->kernel, pair, member, SYMGAME_TERM_DEPAIR);
  return depair;
}

Parameter * SymGame_Parameter_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  Declaration *param = argv[1].value;
  return param;
}

PathApplication * SymGame_PathApplication_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Type) path = argv[0].value;
  REFER(const Type) arg = argv[2].value;
  // TODO: Type Check
  DependentFunctionType *type = SGknl_add_bin_term(context->kernel, path, arg, SYMGAME_TERM_PATH_APPLY);
  return type;
}

PathType * SymGame_PathType_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Term) left = argv[0].value;
  REFER(const Term) right = argv[2].value;
  REFER(const Type) habitat = argv[4].value;
  // TODO: Type Check
  DependentFunctionType *type = SGknl_construct_path_type(context->kernel, left, right, habitat);
  return type;
}

ProductType * SymGame_ProductType_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Type) left = argv[0].value;
  REFER(const Type) right = argv[2].value;
  // TODO: Type Check
  PairDecompose *depair = SGknl_construct_normal_type(context->kernel, left, right, SYMGAME_TYPE_DEP_PAIR);
  return depair;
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

Term * SymGame_Term_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

Term * SymGame_Term_1 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

Term * SymGame_Term_2 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

Term * SymGame_Term_3 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

Term * SymGame_Term_4 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

Term * SymGame_Term_5 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

TermApplication * SymGame_TermApplication_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Type) func = argv[0].value;
  REFER(const Type) arg = argv[2].value;
  // TODO: Type Check
  DependentFunctionType *type = SGknl_construct_normal_type(context->kernel, func, arg, SYMGAME_TYPE_DEP_PAIR);
  return type;
}

TermAtom * SymGame_TermAtom_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

TermAtom * SymGame_TermAtom_1 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

TermAtom * SymGame_TermAtom_2 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

TermAtom * SymGame_TermAtom_3 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

TermBody * SymGame_TermBody_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[1].value;
}

TermIntro * SymGame_TermIntro_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

TermIntro * SymGame_TermIntro_1 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

TermIntro * SymGame_TermIntro_2 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

TermIntro * SymGame_TermIntro_3 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

Type * SymGame_Type_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

Type * SymGame_Type_1 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

Type * SymGame_Type_2 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

Type * SymGame_Type_3 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

Type * SymGame_Type_4 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

Type * SymGame_Type_5 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

Type * SymGame_Type_6 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

TypeApplication * SymGame_TypeApplication_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Type) dep_type = argv[0].value;
  REFER(const Type) arg = argv[2].value;
  // TODO: Type Check
  TypeApplication *type = SGknl_construct_normal_type(context->kernel, dep_type, arg, SYMGAME_TYPE_TYPE_APPLY);
  return type;
}

TypeAtom * SymGame_TypeAtom_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[1].value;
}

TypeAtom * SymGame_TypeAtom_1 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

TypeAtom * SymGame_TypeAtom_2 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

TypeIntro * SymGame_TypeIntro_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

TypeIntro * SymGame_TypeIntro_1 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

