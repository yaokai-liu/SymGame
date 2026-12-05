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
#include <Aldas/stack.h>

Argument * SymGame_Argument_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[1].value;
}

CopairCompose * SymGame_CopairCompose_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Term) term = argv[1].value;
  REFER(const Type) type = argv[3].value;
  CopairDecompose* decompose = SGknl_add_bin_term(context->kernel,term, type, SYMGAME_TERM_COPAIR_LINJ);
  return decompose;
}

CopairCompose * SymGame_CopairCompose_1 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Term) term = argv[1].value;
  REFER(const Type) type = argv[3].value;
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
  REFER(const Term) v_term = SymGameContext_add_var_by_ident(context, ident, type, allocator);
  if (!v_term) {
    // TODO: multi-defined
    return nullptr;
  }
  Declaration *declaration = allocator->calloc(1, sizeof(Declaration));
  declaration->ident = ident;
  declaration->type = type;
  return declaration;
}

Deductive * SymGame_Deductive_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

DeductiveCase * SymGame_DeductiveCase_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

DeductiveCase * SymGame_DeductiveCase_1 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

DeductiveCases * SymGame_DeductiveCases_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

DeductiveCases * SymGame_DeductiveCases_1 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

Definition * SymGame_Definition_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  Declaration *param = argv[1].value;
  REFER(const Term) term = argv[2].value;

  REFER(const Term) term_type = SGknl_get_term_type(context->kernel, term);
  REFER(const Term) param_type = SGknl_get_term_type(context->kernel, param->type);
  if (term_type != param_type) {
    // TODO: TypeError
    return nullptr;
  }
  if (SGknl_is_type(context->kernel, term_type)) {
    AVLTree_set(context->type_tree, (uint64_t)param->ident, (void *)term);
  } else {
    AVLTree_set(context->var_tree, (uint64_t)param->ident, (void *)term);
  }
  return param;
}

Definition * SymGame_Definition_1 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  Declaration *param = argv[1].value;

  AVLTree_set(context->type_tree, (uint64_t)param->ident, (void *)param->type);
  AVLTree_set(context->var_tree, (uint64_t)param->ident, nullptr);
  return param;
}

Definition * SymGame_Definition_2 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
 return nullptr;
}

DependentFunctionType * SymGame_DependentFunctionType_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *allocator) {
  Declaration *param = argv[1].value;
  REFER(const Type) result = argv[3].value;
  REFER(const Term) term = SymGameContext_get_var(context, param->ident);
  DependentFunctionType *type = SGknl_construct_normal_type(context->kernel, term, result, SYMGAME_TYPE_DEP_FUNC);
  SymGameContext_unbind_var(context, param->ident);
  allocator->free(param);
  return type;
}

DependentPairType * SymGame_DependentPairType_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *allocator) {
  Declaration *param = argv[1].value;
  REFER(const Type) right = argv[3].value;
  REFER(const Term) left = SymGameContext_get_var(context, param->ident);
  DependentFunctionType *type = SGknl_construct_normal_type(context->kernel, left, right, SYMGAME_TYPE_DEP_PAIR);
  SymGameContext_unbind_var(context, param->ident);
  allocator->free(param);
  return type;
}

FunctionType * SymGame_FunctionType_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Type) param = argv[0].value;
  REFER(const Type) result = argv[2].value;
  DependentFunctionType *type = SGknl_construct_normal_type(context->kernel, param, result, SYMGAME_TYPE_DEP_FUNC);
  return type;
}

InductiveAxiom * SymGame_InductiveAxiom_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

InductiveBranch * SymGame_InductiveBranch_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

InductiveDefinition * SymGame_InductiveDefinition_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

InductiveDefinition * SymGame_InductiveDefinition_1 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

InductiveDefinition * SymGame_InductiveDefinition_2 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

InductiveInduction * SymGame_InductiveInduction_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator){
  return nullptr;
}

InductiveRecursion * SymGame_InductiveRecursion_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator){
  return nullptr;
}

InductiveSentences * SymGame_InductiveSentences_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

InductiveSentences * SymGame_InductiveSentences_1 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

InductiveSentences * SymGame_InductiveSentences_2 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

InductiveSentences * SymGame_InductiveSentences_3 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}


LambdaFunction * SymGame_LambdaFunction_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *allocator) {
  Declaration *param = argv[1].value;
  REFER(const Term) body = argv[2].value;
  REFER(const Term) term = SymGameContext_get_var(context, param->ident);
  LambdaFunction *func = SGknl_add_bin_term(context->kernel, term, body, SYMGAME_TERM_LAMBDA);
  SymGameContext_unbind_var(context, param->ident);
  allocator->free(param);
  return func;
}

LambdaFunction * SymGame_LambdaFunction_1 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *allocator) {
  Declaration *param = argv[1].value;
  REFER(const Term) body = argv[2].value;
  REFER(const Term) term = SymGameContext_get_var(context, param->ident);
  LambdaFunction *func = SGknl_add_bin_term(context->kernel, term, body, SYMGAME_TERM_LAMBDA);
  SymGameContext_unbind_var(context, param->ident);
  allocator->free(param);
  return func;
}

Namespace * SymGame_Namespace_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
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

PairDecompose * SymGame_PairDecompose_1 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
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

Proof * SymGame_Proof_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

Proof * SymGame_Proof_1 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

ProofSentence * SymGame_ProofSentence_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

ProofSentence * SymGame_ProofSentence_1 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

ProofSentence * SymGame_ProofSentence_2 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

ProofSentence * SymGame_ProofSentence_3 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}


ReflTerm * SymGame_ReflTerm_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

Rewritten * SymGame_Rewritten_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

Rewritten * SymGame_Rewritten_1 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

Rewritten * SymGame_Rewritten_2 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

Rewritten * SymGame_Rewritten_3 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

Rewritten * SymGame_Rewritten_4 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

Rewritten * SymGame_Rewritten_5 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}


Sentence * SymGame_Sentence_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

Sentence * SymGame_Sentence_1 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

Sentence * SymGame_Sentence_2 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

Sentences * SymGame_Sentences_EXT (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

Sentences * SymGame_Sentences_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

Sentences * SymGame_Sentences_1 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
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

Term * SymGame_Term_6 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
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

TermParamApplication * SymGame_TermParamApplication_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

TermParamApplication * SymGame_TermParamApplication_1 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

Theorem * SymGame_Theorem_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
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
  // TODO: check if term is type
  return argv[1].value;
}

TypeAtom * SymGame_TypeAtom_2 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

TypeAtom * SymGame_TypeAtom_3 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

TypeIntro * SymGame_TypeIntro_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

TypeIntro * SymGame_TypeIntro_1 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

