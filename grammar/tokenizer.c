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
#include "SymGame/kernel.h"

typedef struct Tokenizer {
  const Allocator *allocator;
  const char *src;
  uint32_t offset;
  uint32_t lineno;
  uint32_t column;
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
  return tokenizer;
}

void Tokenizer_destroy(Tokenizer *tokenizer) {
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
  const uint32_t length = single_tokenize(pText, token, allocator);
  if (token->type == SymGame_TOKEN_BAD_TOKEN) {
    errInfo->start.lineno = tokenizer->lineno;
    errInfo->start.column = tokenizer->column;
    errInfo->start.offset = tokenizer->offset;
    errInfo->end = errInfo->start;
    errInfo->code = SYMGAME_ERROR_UNRECOGNIZED_SYMBOL;
    return errInfo->code;
  }
  if (token->type == SymGame_TOKEN_IDENTIFIER) {
    REFER(Identifier) v_ident = Trie_get(CONTEXT->ident_trie, token->value);
    if (!v_ident) {
      REFER(char) v_name = Array_last_virt(CONTEXT->ident_array) + 1;
      Array_append(CONTEXT->ident_array, token->value, token->length + 1);
      const Identifier ident = { .name = v_name };
      Array_append(CONTEXT->ident_array, &ident, 1);
      v_ident = Array_last_virt(CONTEXT->ident_array);
      Trie_set(CONTEXT->ident_trie, token->value, v_ident);
    }
    allocator->free(token->value);
    token->value = v_ident;
  }
  tokenizer->offset += length;
  tokenizer->column += length;
  return SYMGAME_SUCCESS;
}
