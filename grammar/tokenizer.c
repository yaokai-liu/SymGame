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

#define SYMGAME_KEYWORD_COUNT     21
static const struct TerminalToken {
  const char *pattern;
  uint32_t    length;
  uint32_t    type;
  void *      value;
} TERMINAL_TOKENS[] = {
#define terminal_val(_pattern, _type, _value) { .pattern = _pattern, .length = lenof(_pattern), .type = SymGame_TOKEN_##_type, .value = _value }
terminal_val("if", IF, nullptr),
terminal_val("sum", SUM, nullptr),
terminal_val("else", ELSE, nullptr),
terminal_val("case", CASE, nullptr),
terminal_val("eval", EVAL, nullptr),
terminal_val("prod", PROD, nullptr),
terminal_val("pair", PAIR, nullptr),
terminal_val("True", TRUE, nullptr),
terminal_val("False", FALSE, nullptr),
terminal_val("check", CHECK, nullptr),
terminal_val("Top", FACE_TOP, nullptr),
terminal_val("define", DEFINE, nullptr),
terminal_val("copair", COPAIR, nullptr),
terminal_val("Path", PATH_TYPE, nullptr),
terminal_val("Bottom", FACE_BOT, nullptr),
terminal_val("typedef", TYPEDEF, nullptr),
terminal_val("Interval", INTERVAL, nullptr),
terminal_val("Inter1", INTERVAL_1, nullptr),
terminal_val("Inter0", INTERVAL_0, nullptr),
terminal_val("transport", TRANSPORT, nullptr),
terminal_val("homocomp", HOMO_COMPOSE, nullptr),

terminal_val("@", AT, nullptr),
terminal_val("||", OR, nullptr),
terminal_val(".", DOT, nullptr),
terminal_val("!", NOT, nullptr),
terminal_val("&&", AND, nullptr),
terminal_val("&", REFL, nullptr),
terminal_val("~", TILDE, nullptr),
terminal_val(",", COMMA, nullptr),
terminal_val(":", COLON, nullptr),
terminal_val("=", EQUAL, nullptr),
terminal_val("$", LAMBDA, nullptr),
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

typedef struct Tokenizer {
  const Allocator *allocator;
  const char *src;
  uint32_t offset;
  uint32_t lineno;
  uint32_t column;
  CharTrie *trie;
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
  for (uint32_t i = 0; i < (sizeof(TERMINAL_TOKENS) / sizeof(TERMINAL_TOKENS[0])); i ++) {
    const struct TerminalToken *token = &TERMINAL_TOKENS[i];
    CharTrie_set(tokenizer->trie, token->pattern, (void *)token, 0);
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
  const struct TerminalToken * terminal = CharTrie_match(tokenizer->trie, pText, 0);
  if (terminal) {
    if (terminal - TERMINAL_TOKENS < SYMGAME_KEYWORD_COUNT) {
      if (isIdentChar(pText + terminal->length)) { goto __tokenize_non_fixed_length_terminal; }
    }
    token->type = terminal->type;
    token->value = terminal->value;
    token->length = terminal->length;
    length = terminal->length;
  } else {__tokenize_non_fixed_length_terminal:
    length = single_tokenize(pText, token, allocator);
    if (token->type == SymGame_TOKEN_BAD_TOKEN) {
      errInfo->start.lineno = tokenizer->lineno;
      errInfo->start.column = tokenizer->column;
      errInfo->start.offset = tokenizer->offset;
      errInfo->end = errInfo->start;
      errInfo->code = SYMGAME_ERROR_UNRECOGNIZED_SYMBOL;
      return errInfo->code;
    }
    if (token->type == SymGame_TOKEN_IDENTIFIER) {
      REFER(Identifier) v_ident = CharTrie_get(CONTEXT->ident_trie, token->value, token->length);
      if (!v_ident) {
        REFER(char) v_name = Array_last_virt(CONTEXT->ident_array) + 1;
        Array_append(CONTEXT->ident_array, token->value, token->length + 1);
        const Identifier ident = { .name = v_name };
        Array_append(CONTEXT->ident_array, &ident, 1);
        v_ident = Array_last_virt(CONTEXT->ident_array);
        Trie_set(CONTEXT->ident_trie, token->value, v_ident, token->length);
      }
      token->value = v_ident;
    }
  }
  tokenizer->offset += length;
  tokenizer->column += length;
  return SYMGAME_SUCCESS;
}
