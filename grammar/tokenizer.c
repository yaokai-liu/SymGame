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
 * Module Name: grammar/tokenize
 * Filename: tokenizer.c
 * Creator: Yaokai Liu
 * Create Date: 2026-11-30
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/
#include "tokenizer.h"
#include "tokenize.h"
#include "generated/tokens.gen.h"
#include "SymGame/enum.h"
#define lenof(_str_literal) (sizeof(_str_literal) - 1)

#define isSign(pText)             ((*(pText) == '-') || (*(pText) == '+'))
#define isDot(pText)              ((*(pText) == '.'))
#define isHexLetter(pText)        (('a' <= *(pText) && *(pText) <= 'f') || ('A' <= *(pText) && *(pText) <= 'F'))
#define isIdentChar(pText)          (startswithLetter(pText) || isDecDigital(pText) || (*(pText) == '_'))
#define startswithLetter(pText)   (('a' <= *(pText) && *(pText) <= 'z') || ('A' <= *(pText) && *(pText) <= 'Z'))
#define isSeparator(pText)        (*(pText) == '\'' || *(pText) == '_')
#define isExponer(pText)          (*(pText) == 'e' || *(pText) == 'E' || *(pText) == 'p' || *(pText) == 'P')
#define isDecmier(pText)          (*(pText) == 'd' || *(pText) == 'D')
#define isFloater(pText)          (*(pText) == 'f' || *(pText) == 'F' || *(pText) == 'g' || *(pText) == 'G')
#define isSigned(pText)           (*(pText) == 's' || *(pText) == 'S')
#define isUnsigned(pText)         (*(pText) == 'u' || *(pText) == 'U')
#define isSizeHinter(pText)       (*(pText) == 'l' || *(pText) == 'L')
#define isHyphen(pText)           (*(pText) == '-' || *(pText) == '_')
#define isHexPrefix(pText)        (*(pText) == 'x' || *(pText) == 'X')
#define isDecPrefix(pText)        (*(pText) == 'd' || *(pText) == 'D')
#define isOctPrefix(pText)        (*(pText) == 'o' || *(pText) == 'O')
#define isBinPrefix(pText)        (*(pText) == 'b' || *(pText) == 'B')
#define isLAngleBracket(pText)    (*(pText) == '<')
#define isRAngleBracket(pText)    (*(pText) == '>')
#define isBinDigital(pText) (('0' == *(pText) || *(pText) == '1'))
#define isOctDigital(pText) (('0' <= *(pText) && *(pText) <= '7'))
#define isDecDigital(pText) (('0' <= *(pText) && *(pText) <= '9'))
#define isHexDigital(pText) (isDecDigital(pText) || isHexLetter(pText))

typedef struct TerminalToken {
  const char *pattern;
  uint32_t    length;
  uint32_t    type;
  void *      value;
} Terminal;
#define terminal_val(_pattern, _type, _value) {   \
  .pattern = _pattern, .length = lenof(_pattern), \
  .type = SymGame_TOKEN_##_type, .value = _value, \
}
static const Terminal CONST_KEYWORDS[] = {
  terminal_val("#eval", EVAL, nullptr),
  terminal_val("#check", CHECK, nullptr),
  terminal_val("#include", INCLUDE, nullptr),

  terminal_val("inr", INR, nullptr),
  terminal_val("inl", INL, nullptr),
  terminal_val("sum", SUM, nullptr),
  terminal_val("refl", REFL, nullptr),
  terminal_val("prod", PROD, nullptr),
  terminal_val("exists", SUM, nullptr),
  terminal_val("forall", PROD, nullptr),
  terminal_val("lambda", LAMBDA, nullptr),

  terminal_val("by", BY, nullptr),
  terminal_val("auto", AUTO, nullptr),
  terminal_val("case", CASE, nullptr),
  terminal_val("from", FROM, nullptr),
  terminal_val("with", WITH, nullptr),
  terminal_val("exact", EXACT, nullptr),
  terminal_val("match", MATCH, nullptr),
  terminal_val("means", MEANS, nullptr),
  terminal_val("intro", INTRO, nullptr),
  terminal_val("axiom", AXIOM, nullptr),
  terminal_val("define", DEFINE, nullptr),
  terminal_val("typedef", TYPEDEF, nullptr),
  terminal_val("theorem", THEOREM, nullptr),
  terminal_val("conflict", CONFLICT, nullptr),
  terminal_val("inductor", INDUCTOR, nullptr),
  terminal_val("recursor", RECURSOR, nullptr),
  terminal_val("inductive", INDUCTIVE, nullptr),
  terminal_val("namespace", NAMESPACE, nullptr),
};
static const Terminal CONST_SYMBOLS[] = {
  terminal_val("@", AT, nullptr),
  terminal_val("+", PLUS, nullptr),
  terminal_val(".", DOT, nullptr),
  terminal_val("!", NOT, nullptr),
  terminal_val("*", TIMES, nullptr),
  terminal_val("~", TILDE, nullptr),
  terminal_val(",", COMMA, nullptr),
  terminal_val(":", COLON, nullptr),
  terminal_val("=", EQUAL, nullptr),
  terminal_val(";", SEMICOLON, nullptr),
  terminal_val("<-", LEFT_ARROW, nullptr),
  terminal_val("->", RIGHT_ARROW, nullptr),
  terminal_val("::", DOUBLE_COLON, nullptr),
  terminal_val("==", DOUBLE_EQUAL, nullptr),
  terminal_val("?", QUESTION_MARK, nullptr),
  terminal_val("(", LEFT_PARENTHESIS, nullptr),
  terminal_val(")", RIGHT_PARENTHESIS, nullptr),
  terminal_val("<", LEFT_ANGLE_BRACKET, nullptr),
  terminal_val(">", RIGHT_ANGLE_BRACKET, nullptr),
  terminal_val("{", LEFT_CURLY_BRACKET, nullptr),
  terminal_val("}", RIGHT_CURLY_BRACKET, nullptr),
  terminal_val("[", LEFT_SQUARE_BRACKET, nullptr),
  terminal_val("]", RIGHT_SQUARE_BRACKET, nullptr),
};
static const Terminal BUILTIN_TYPES[] = {
  terminal_val("Unit", TYPE, nullptr),
  terminal_val("Bool", TYPE, nullptr),
  // terminal_val("Interval", INTERVAL, nullptr),
};
static const Terminal BUILTIN_VARIABLES[] = {
  terminal_val("one", VAL_LITERAL, "Unit"),
  terminal_val("true", VAL_LITERAL, "Bool"),
  terminal_val("false", VAL_LITERAL, "Bool"),
  // terminal_val("Inter1", INTERVAL_1, "Interval"),
  // terminal_val("Inter0", INTERVAL_0, "Interval"),
};

#define CONST_KEYWORD_COUNT  ((ptrdiff_t)(sizeof(CONST_KEYWORDS) / sizeof(Terminal)))
#define CONST_SYMBOL_COUNT  ((ptrdiff_t)(sizeof(CONST_SYMBOLS) / sizeof(Terminal)))
#define BUILTIN_TYPE_COUNT  ((ptrdiff_t)(sizeof(BUILTIN_TYPES) / sizeof(Terminal)))
#define BUILTIN_VARIABLE_COUNT  ((ptrdiff_t)(sizeof(BUILTIN_VARIABLES) / sizeof(Terminal)))

typedef struct Tokenizer {
  const Allocator *allocator;
  const char *src;
  uint32_t offset;
  uint32_t lineno;
  uint32_t column;
  CharTrie *trie;
  Array *builtin_array;
  SymGameContext *context;
} Tokenizer;

Tokenizer *Tokenizer_new(const char *src, SymGameContext *context, const Allocator *allocator) {
  Tokenizer *tokenizer = allocator->calloc(1, sizeof(Tokenizer));
  tokenizer->allocator = allocator;
  tokenizer->context = context;
  tokenizer->lineno = 1;
  tokenizer->column = 1;
  tokenizer->src = src;
  tokenizer->offset = 0;

  tokenizer->trie = CharTrie_new(allocator);
  for (uint32_t i = 0; i < CONST_KEYWORD_COUNT; i ++) {
    const Terminal *token = &CONST_KEYWORDS[i];
    CharTrie_set(tokenizer->trie, token->pattern, (void *)token, 0);
  }
  for (uint32_t i = 0; i < CONST_SYMBOL_COUNT; i ++) {
    const Terminal *token = &CONST_SYMBOLS[i];
    CharTrie_set(tokenizer->trie, token->pattern, (void *)token, 0);
  }

  tokenizer->builtin_array = Array_new(sizeof(Terminal), SYMGAME_CTR_VAR_ARRAY, allocator);
  for (uint32_t i = 0; i < BUILTIN_TYPE_COUNT; i ++) {
    const Terminal *token = &BUILTIN_TYPES[i];
    const uint64_t level = (uint64_t)token->value;
    REFER(const Term) v_term = SymGameContext_add_type_var(context, token->pattern, token->length, level, allocator);
    Terminal terminal = {};
    allocator->memcpy(&terminal, token, sizeof(Terminal));
    terminal.value = (void *)v_term;
    Array_append(tokenizer->builtin_array, &terminal, 1);
    REFER(Terminal) v_terminal = Array_last_virt(tokenizer->builtin_array);
    CharTrie_set(tokenizer->trie, token->pattern, v_terminal, 0);
  }
  for (uint32_t i = 0; i < BUILTIN_VARIABLE_COUNT; i ++) {
    const Terminal *token = &BUILTIN_VARIABLES[i];
    REFER(const Identifier) v_type_var = CharTrie_get(context->ident_trie, token->value, 0);
    REFER(const Term) type = SymGameContext_get_type_var(context, v_type_var);
    REFER(const Term) v_term = SymGameContext_add_var_by_name(context, token->pattern, token->length, type, allocator);
    Terminal terminal = {};
    allocator->memcpy(&terminal, token, sizeof(Terminal));
    terminal.value = (void *)v_term;
    Array_append(tokenizer->builtin_array, &terminal, 1);
    REFER(Terminal) v_terminal = Array_last_virt(tokenizer->builtin_array);
    CharTrie_set(tokenizer->trie, token->pattern, v_terminal, 0);
  }
  return tokenizer;
}

void Tokenizer_destroy(Tokenizer *tokenizer) {
  CharTrie_destroy(tokenizer->trie);
  tokenizer->allocator->free(tokenizer);
}

#define pText (tokenizer->src + tokenizer->offset)
#define CONTEXT (tokenizer->context)
uint32_t Tokenizer_next(Tokenizer *tokenizer, Token *token, ErrInfo *errInfo,
                           const Allocator *allocator) {
  tokenizer->offset += pass_space(pText, &tokenizer->lineno, &tokenizer->column);
  token->type = SymGame_TOKEN_BAD_TOKEN;
  token->start.lineno = tokenizer->lineno;
  token->start.column = tokenizer->column;
  token->start.offset = tokenizer->offset;
  if (!*pText) {
    token->length = 0;
    token->value = nullptr;
    token->type = SymGame_TOKEN_TERMINATOR;
    return SYMGAME_SUCCESS;
  }

  uint32_t length;
  const Terminal * terminal = CharTrie_match(tokenizer->trie, pText, 0);
  if (0 <= terminal - CONST_SYMBOLS && terminal - CONST_SYMBOLS < CONST_SYMBOL_COUNT) {
    token->type = terminal->type;
    token->value = terminal->value;
    token->length = terminal->length;
    length = terminal->length;
    tokenizer->offset += length;
    tokenizer->column += length;
    return SYMGAME_SUCCESS;
  }
  if (0 <= terminal - CONST_KEYWORDS && terminal - CONST_KEYWORDS < CONST_KEYWORD_COUNT) {
    if (isIdentChar(pText + terminal->length)) { goto __tokenize_non_fixed_length_terminal; }
    token->type = terminal->type;
    token->value = terminal->value;
    token->length = terminal->length;
    length = terminal->length;
    tokenizer->offset += length;
    tokenizer->column += length;
    return SYMGAME_SUCCESS;
  }
  terminal = Array_virt2real(tokenizer->builtin_array, terminal);
  if (terminal) {
    token->type = terminal->type;
    token->value = terminal->value;
    token->length = terminal->length;
    length = terminal->length;
    tokenizer->offset += length;
    tokenizer->column += length;
    return SYMGAME_SUCCESS;
  }
__tokenize_non_fixed_length_terminal:
  length = single_tokenize(pText, token, allocator);
  if (token->type == SymGame_TOKEN_BAD_TOKEN) {
    errInfo->start.lineno = tokenizer->lineno;
    errInfo->start.column = tokenizer->column;
    errInfo->start.offset = tokenizer->offset;
    errInfo->end = errInfo->start;
    errInfo->code = SYMGAME_ERROR_UNRECOGNIZED_SYMBOL;
    return errInfo->code;
  }
  if (token->type == SymGame_TOKEN_UNIVERSE) {
    token->value = (void *)universe_term((uint64_t)token->value);
  }
  if (token->type == SymGame_TOKEN_IDENTIFIER) {
    REFER(Identifier) v_ident = CharTrie_get(CONTEXT->ident_trie, token->value, token->length);
    if (!v_ident) {
      REFER(char) v_name = Array_last_virt(CONTEXT->name_array) + 1;
      Array_append(CONTEXT->name_array, token->value, token->length);
      Array_append(CONTEXT->name_array, "\0", 1);
      const Identifier ident = { .name = v_name };
      Array_append(CONTEXT->ident_array, &ident, 1);
      v_ident = Array_last_virt(CONTEXT->ident_array);
      CharTrie_set(CONTEXT->ident_trie, token->value, v_ident, token->length);
      token->value = v_ident;
    } else {
      token->value = (void *)SymGameContext_get_ident_info(CONTEXT, v_ident, &token->type);
      if (!token->value) {
        token->type = SymGame_TOKEN_IDENTIFIER;
        token->value = v_ident;
      }
    }
  }
  tokenizer->offset += length;
  tokenizer->column += length;
  return SYMGAME_SUCCESS;
}
