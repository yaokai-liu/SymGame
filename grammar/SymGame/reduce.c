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
  REFER(const Type) type = argv[3].value;
  CopairDecompose* decompose = SGknl_add_copair_inl(context->kernel,term, type);
  return decompose;
}

CopairCompose * SymGame_CopairCompose_1 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Term) term = argv[1].value;
  REFER(const Type) type = argv[3].value;
  CopairDecompose* decompose = SGknl_add_copair_inr(context->kernel,type, term);
  return decompose;
}

CopairDecompose * SymGame_CopairDecompose_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Term) scrutinee = argv[0].value;
  REFER(const Term) res_if = argv[2].value;
  REFER(const Term) res_else = argv[4].value;
  REFER(const Term) branch = SGknl_add_branch(context->kernel,res_if, res_else);
  CopairDecompose* decompose = SGknl_add_decopair(context->kernel,scrutinee, branch);
  return decompose;
}

CopairDecompose * SymGame_CopairDecompose_1 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Term) scrutinee = argv[0].value;
  REFER(const Term) res_if = argv[2].value;
  REFER(const Term) res_else = argv[4].value;
  REFER(const Term) branch = SGknl_add_branch(context->kernel,res_if, res_else);
  CopairDecompose* decompose = SGknl_add_decopair(context->kernel,scrutinee, branch);
  return decompose;
}

CoproductType * SymGame_CoproductType_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  Type *left = argv[1].value;
  Type *right = argv[3].value;
  CoproductType *type = SGknl_add_coproduct_type(context->kernel, left, right);
  return type;
}

Declaration * SymGame_Declaration_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *allocator) {
  REFER(const char) v_ident = argv[0].pattern;
  REFER(const Type) v_type = argv[2].value;
  REFER(const Term) v_term = SGknl_add_variable(context->kernel, v_type, context->var_index);
  if (is_universe(v_type)) {
    Symtable_rewrite_pattern(context->symtable, v_ident, SymGame_TOKEN_TYPE, (void *)v_term);
  } else {
    Symtable_rewrite_pattern(context->symtable, v_ident, SymGame_TOKEN_VARIABLE, (void *)v_term);
  }
  context->var_index += 1;
  Declaration *declaration = allocator->calloc(1, sizeof(Declaration));
  declaration->ident = v_ident;
  declaration->var = v_term;
  declaration->type = v_type;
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
  if (term_type != param->type) {
    // TODO: TypeError
    return nullptr;
  }
  Symtable_rewrite_pattern(context->symtable, param->ident, SymGame_TOKEN_VARIABLE, (void *)term);
  param->var = term;
  return param;
}

Definition * SymGame_Definition_1 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  Declaration *param = argv[1].value;
  Symtable_rewrite_pattern(context->symtable, param->ident, SymGame_TOKEN_TYPE, (void *)param->type);
  return param;
}

Definition * SymGame_Definition_2 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  Declaration *param = argv[1].value;
  Symtable_rewrite_pattern(context->symtable, param->ident, SymGame_TOKEN_TYPE, (void *)param->type);
  return param;
}

Definition * SymGame_Definition_3 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
 return nullptr;
}

DependentFunctionType * SymGame_DependentFunctionType_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *allocator) {
  Declaration *param = argv[1].value;
  REFER(const Type) result = argv[2].value;
  REFER(const Type) dep_func_type = SGknl_add_dep_func_type(context->kernel, param->type, result);
  Symtable_rewrite_pattern(context->symtable, param->ident, SymGame_TOKEN_IDENTIFIER, nullptr);
  Array_pop_last(context->param_array, nullptr, 1, false);
  context->param_index -= 1;
  allocator->free(param);
  return dep_func_type;
}

DependentPairType * SymGame_DependentPairType_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *allocator) {
  Declaration *param = argv[1].value;
  REFER(const Type) right = argv[2].value;
  REFER(const Type) dep_pair_type = SGknl_add_dep_pair_type(context->kernel, param->type, right);
  Symtable_rewrite_pattern(context->symtable, param->ident, SymGame_TOKEN_IDENTIFIER, nullptr);
  Array_pop_last(context->param_array, nullptr, 1, false);
  context->param_index -= 1;
  allocator->free(param);
  return dep_pair_type;
}

FunctionType * SymGame_FunctionType_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Type) param_type = argv[0].value;
  REFER(const Type) result = argv[2].value;
  FunctionType *type = SGknl_add_dep_func_type(context->kernel, param_type, result);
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

Intrometer * SymGame_Intrometer_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

LambdaFunction * SymGame_LambdaFunction_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *allocator) {
  Parameter *param = argv[1].value;
  REFER(const Term) body = argv[2].value;
  REFER(const Type) func = SGknl_add_lambda_func(context->kernel, param->type, body);
  Symtable_rewrite_pattern(context->symtable, param->ident, SymGame_TOKEN_IDENTIFIER, nullptr);
  Array_pop_last(context->param_array, nullptr, 1, false);
  context->param_index -= 1;
  allocator->free(param);
  return func;
}

LambdaFunction * SymGame_LambdaFunction_1 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *allocator) {
  Parameter *param = argv[1].value;
  REFER(const Term) body = argv[2].value;
  REFER(const Type) func = SGknl_add_lambda_func(context->kernel, param->type, body);
  Symtable_rewrite_pattern(context->symtable, param->ident, SymGame_TOKEN_IDENTIFIER, nullptr);
  Array_pop_last(context->param_array, nullptr, 1, false);
  context->param_index -= 1;
  allocator->free(param);
  return func;
}

Namespace * SymGame_Namespace_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  REFER(const char) v_ident = argv[1].pattern;
  // TODO
  return v_ident;
}

PairCompose * SymGame_PairCompose_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Term) left = argv[1].value;
  REFER(const Term) right = argv[3].value;
  PairCompose *pair = SGknl_add_pair(context->kernel, left, right);
  return pair;
}

PairDecompose * SymGame_PairDecompose_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Term) pair = argv[0].value;
  // TODO: Type Check
  PairDecompose *depair = SGknl_add_depair(context->kernel, pair, SYMGAME_MEMBER_LEFT);
  return depair;
}

PairDecompose * SymGame_PairDecompose_1 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator * allocator) {
  REFER(const Term) pair = argv[0].value;
  // TODO: Type Check
  PairDecompose *depair = SGknl_add_depair(context->kernel, pair, SYMGAME_MEMBER_RIGHT);
  return depair;
}

Parameter * SymGame_Parameter_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator * allocator) {
  Declaration *param = argv[1].value;
  Term var = {};
  SGknl_pop_last_term(context->kernel, &var);
  var.tag = SYMGAME_TERM_PARAMETER;
  var.value.var.index = -1;
  var.value.var.level = context->param_index;
  Array_append(context->param_array, &var, 1);
  REFER(const Term) v_param = Array_last_virt(context->param_array);
  if (is_universe(param->type)) {
    Symtable_rewrite_pattern(context->symtable, param->ident, SymGame_TOKEN_TYPE_PARAMETER, (void *)v_param);
  } else {
    Symtable_rewrite_pattern(context->symtable, param->ident, SymGame_TOKEN_PARAMETER, (void *)v_param);
  }
  context->param_index += 1;
  context->var_index -= 1;
  param->var = v_param;
  return param;
}

Parameter * SymGame_Parameter_1 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator * allocator) {
  Declaration *param = argv[1].value;
  Term var = {};
  SGknl_pop_last_term(context->kernel, &var);
  var.tag = SYMGAME_TERM_PARAMETER;
  var.value.var.index = -1;
  var.value.var.level = context->param_index;
  Array_append(context->param_array, &var, 1);
  REFER(const Term) v_param = Array_last_virt(context->param_array);
  if (is_poly_universe(param->type)) {
    Symtable_rewrite_pattern(context->symtable, param->ident, SymGame_TOKEN_TYPE_PARAMETER, (void *)v_param);
  } else {
    Symtable_rewrite_pattern(context->symtable, param->ident, SymGame_TOKEN_PARAMETER, (void *)v_param);
  }
  context->param_index += 1;
  context->var_index -= 1;
  param->var = v_param;
  return param;
}

PathType * SymGame_PathType_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Term) left = argv[0].value;
  REFER(const Term) right = argv[2].value;
  REFER(const Type) habitat = argv[4].value;
  // TODO: Type Check
  DependentFunctionType *type = SGknl_add_path_type(context->kernel, left, right, habitat);
  return type;
}

Polymeter * SymGame_Polymeter_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator * allocator) {
  REFER(const char) v_ident = argv[0].pattern;
  REFER(const Type) v_type = argv[2].value;
  REFER(const Term) v_term = SGknl_add_variable(context->kernel, v_type, context->var_index);
  Symtable_rewrite_pattern(context->symtable, v_ident, SymGame_TOKEN_TYPE, (void *)v_term);
  context->var_index += 1;
  Declaration *declaration = allocator->calloc(1, sizeof(Declaration));
  declaration->ident = v_ident;
  declaration->var = v_term;
  declaration->type = v_type;
  return declaration;
}

ProductType * SymGame_ProductType_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Type) left = argv[0].value;
  REFER(const Type) right = argv[2].value;
  // TODO: Type Check
  ProductType *term = SGknl_add_dep_pair_type(context->kernel, left, right);
  return term;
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

ProofSentence * SymGame_ProofSentence_4 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

ProofSentence * SymGame_ProofSentence_5 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

PropRefine * SymGame_PropRefine_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

PropRefine * SymGame_PropRefine_1 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

PropRefine * SymGame_PropRefine_2 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

PropRefine * SymGame_PropRefine_3 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

PropRewritten * SymGame_PropRewritten_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

PropRewritten * SymGame_PropRewritten_1 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

PropRewritten * SymGame_PropRewritten_2 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

PropRewritten * SymGame_PropRewritten_3 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

PropRewritten * SymGame_PropRewritten_4 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

PropRewritten * SymGame_PropRewritten_5 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

PropRewritten * SymGame_PropRewritten_6 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

PropRewritten * SymGame_PropRewritten_7 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

ReflTerm * SymGame_ReflTerm_0 (Token [], SymGameContext *, ErrInfo *, const Allocator *) {
  return nullptr;
}

PropRewritten * SymGame_PropRewritten_8 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return nullptr;
}

Sentence * SymGame_Sentence_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

Sentence * SymGame_Sentence_1 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

Sentence * SymGame_Sentence_2 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

Sentences * SymGame_Sentences_EXT (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

Sentences * SymGame_Sentences_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  Sentences *sentences = argv[0].value;
  Sentence *sentence = argv[1].value;
  Array_append(sentences, sentence, 1);
  return sentences;
}

Sentences * SymGame_Sentences_1 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  Sentence *sentence = argv[0].value;
  Array *sentences = Array_new(sizeof(Sentence), SYMGAME_CTR_SENTENCE, allocator);
  Array_append(sentences, sentence, 1);
  return sentences;
}

Sentences * SymGame_Sentences_2 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  Sentences *sentences = argv[0].value;
  Namespace *_namespace = argv[1].value;
  // TODO: namespace
  return sentences;
}

Sentences * SymGame_Sentences_3 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  Namespace *_namespace = argv[0].value;
  // TODO: namespace
  Array *sentences = Array_new(sizeof(Sentence), SYMGAME_CTR_SENTENCE, allocator);
  return sentences;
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

TermAtom * SymGame_TermAtom_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

TermAtom * SymGame_TermAtom_1 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

TermAtom * SymGame_TermAtom_2 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

TermAtom * SymGame_TermAtom_3 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *allocator) {
  REFER(const Term) v_param = argv[0].value;
  const Term *param = Array_virt2real(context->param_array, v_param);
  const uint64_t level = context->param_index - param->value.var.level;
  v_param = SGknl_add_param(context->kernel, param->type, level);
  return v_param;
}

TermAtom * SymGame_TermAtom_4 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[0].value;
}

TermBody * SymGame_TermBody_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[1].value;
}

TermIntro * SymGame_TermIntro_0 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Type) path = argv[0].value;
  REFER(const Type) arg = argv[2].value;
  // TODO: type check
  DependentFunctionType *type = SGknl_add_path_appl(context->kernel, path, arg);
  return type;
}

TermIntro * SymGame_TermIntro_1 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Type) func = argv[0].value;
  REFER(const Type) arg = argv[1].value;
  // TODO: type check
  return SGknl_add_appl(context->kernel, func, arg);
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

TypeIntro * SymGame_TypeIntro_0 (Token argv[], SymGameContext *, ErrInfo *, const Allocator *) {
  return argv[1].value;
}

TypeIntro * SymGame_TypeIntro_1 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator *) {
  REFER(const Type) dep_type = argv[0].value;
  REFER(const Type) arg = argv[2].value;
  // TODO: type resolve
  TypeApplication *type = nullptr;
  return type;
}

TypeIntro * SymGame_TypeIntro_2 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  REFER(const Term) v_term = argv[1].value;
  // TODO: verification if is type
  return v_term;
}

TypeIntro * SymGame_TypeIntro_3 (Token argv[], SymGameContext *context, ErrInfo *, const Allocator * allocator) {
  REFER(const Term) v_param = argv[0].value;
  const Term *param = Array_virt2real(context->param_array, v_param);
  const uint64_t level = context->param_index - param->value.var.level;
  v_param = SGknl_add_param(context->kernel, param->type, level);
  return v_param;
}

TypeIntro * SymGame_TypeIntro_4 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return argv[0].value;
}

TypeIntro * SymGame_TypeIntro_5 (Token argv[], SymGameContext *, ErrInfo *, const Allocator * allocator) {
  return argv[0].value;
}
