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
#include <Aldas/char-trie.h>
#include "pattern.h"
#include "symtable.h"
#include "tokenize.h"
#include "generated/tokens.gen.h"
#include "generated/terminals.gen.h"
#include "SymGame/enum.h"
#define lenof(_str_literal) (sizeof(_str_literal) - 1)

typedef struct Tokenizer {
  const Allocator *allocator;
  const char *src;
  Location position;
  Symtable *symtable;
} Tokenizer;

Tokenizer *Tokenizer_new(const char *src, Symtable *symtable, const Allocator *allocator) {
  Tokenizer *tokenizer = allocator->calloc(1, sizeof(Tokenizer));
  tokenizer->allocator = allocator;
  tokenizer->symtable = symtable;
  tokenizer->position.lineno = 1;
  tokenizer->position.column = 1;
  tokenizer->position.offset = 0;
  tokenizer->src = src;
  return tokenizer;
}

void Tokenizer_destroy(Tokenizer *tokenizer) {
  tokenizer->allocator->free(tokenizer);
}

#define pText (tokenizer->src + tokenizer->position.offset)
uint32_t Tokenizer_next(Tokenizer *tokenizer, Token *token, ErrInfo *errInfo,
                           const Allocator *allocator) {
  tokenizer->position.offset += pass_space(pText, &tokenizer->position.lineno, &tokenizer->position.column);
  token->type = SymGame_TOKEN_BAD_TOKEN;
  token->start.lineno = tokenizer->position.lineno;
  token->start.column = tokenizer->position.column;
  token->start.offset = tokenizer->position.offset;
  if (!*pText) {
    token->length = 0;
    token->value = nullptr;
    token->type = SymGame_TOKEN_TERMINATOR;
    return SYMGAME_SUCCESS;
  }

  const Terminal *terminal = Symtable_get_terminal_by_pattern(tokenizer->symtable, pText);
  if (terminal) {
    allocator->memcpy(token, terminal, sizeof(Terminal));
  }else {
    single_tokenize(pText, token, allocator);
    if (token->type == SymGame_TOKEN_BAD_TOKEN) {
      errInfo->start.lineno = tokenizer->position.lineno;
      errInfo->start.column = tokenizer->position.column;
      errInfo->start.offset = tokenizer->position.offset;
      errInfo->end = errInfo->start;
      errInfo->code = SYMGAME_ERROR_UNRECOGNIZED_SYMBOL;
      return errInfo->code;
    }
    if (token->type == SymGame_TOKEN_IDENTIFIER) {
      terminal = Symtable_add_terminal(tokenizer->symtable, (const Terminal *)token, allocator);
      allocator->memcpy(token, terminal, sizeof(Terminal));
    }
  }
  token->end = token->start;
  token->end.column += token->length;
  token->end.offset += token->length;
  tokenizer->position.offset += token->length;
  tokenizer->position.column += token->length;
  return SYMGAME_SUCCESS;
}

void Tokenizer_reset(Tokenizer *tokenizer, Location *pos) {
  tokenizer->position = *pos;
}
