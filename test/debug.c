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
 * Module Name: test
 * Filename: debug.c
 * Creator: Yaokai Liu
 * Create Date: 2026-12-03
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#include <stdio.h>
#include "tokenizer.h"
#include "SymGame/parse.h"
#include "generated/tokens.gen.h"

int main() {
  char buffer[4096] = {};
  // FILE *file = fopen("../../example/terminals.sg", "r");
  // FILE *file = fopen("../../example/bool.sg", "r");
  FILE *file = fopen("../../example/nat.sg", "r");
  if (!file) { printf("no such file or directory"); return -1; }
  fseek(file, 0, SEEK_END);
  const size_t length = ftell(file);
  fseek(file, 0, SEEK_SET);
  fread(buffer, sizeof(char), length, file);
  ErrInfo errinfo = {};
  Symtable *symtable = Symtable_new(&STDAllocator);
  Tokenizer *tokenizer = Tokenizer_new(buffer, symtable, &STDAllocator);
  // Token token = {};
  // do {
  //   Tokenizer_next(tokenizer, &token, &errinfo, &STDAllocator);
  //   if (token.type != SymGame_TOKEN_BAD_TOKEN) {
  //     printf("%s [%d:%d]\n", SYMGAME_TOKEN_NAMES[token.type], token.start.lineno, token.start.column);
  //   } else {
  //     printf("BAD TOKEN");
  //     return -1;
  //   }
  // } while (token.type != SymGame_TOKEN_TERMINATOR);
  SymGameContext *context = SymGameContext_new(symtable, &STDAllocator);
  Sentence *sentence = parse(tokenizer, context, &errinfo, &STDAllocator);
  if (!sentence) {
    printf("parse failed at %u:%u-%u:%u\ngrammar state: %u\terror code: %u\ncurrent token: %s",
      errinfo.start.lineno, errinfo.start.column,
      errinfo.end.lineno, errinfo.end.column,
      errinfo.state, errinfo.code,
      SYMGAME_TOKEN_NAMES[errinfo.token]);
    return -1;
  }
  return 0;
}
