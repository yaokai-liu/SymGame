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
 * Filename: tokenize.c
 * Creator: Yaokai Liu
 * Create Date: 2026-11-30
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#include "tokenize.h"

#include <string.h>

#include "token.h"
#include "generated/tokens.gen.h"
#define lenof(_str_literal) (sizeof(_str_literal) - 1)

#define isSign(pText)             ((*(pText) == '-') || (*(pText) == '+'))
#define isDot(pText)              ((*(pText) == '.'))
#define isHexLetter(pText)        (('a' <= *(pText) && *(pText) <= 'f') || ('A' <= *(pText) && *(pText) <= 'F'))
#define isIdentChar(pText)          (startswithLetter(pText) || isDecDigital(pText) || (*(pText) == '_') || (*(pText) == '-'))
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

static uint32_t strcmp_o(const char *str1, const char * str2);
static uint32_t tokenize_number(const char * input, Token *result, const Allocator * allocator);
static uint32_t tokenize_digits(const char * input, Token *result, const Allocator * allocator);
static uint32_t tokenize_identifier(const char * input, Token *result, const Allocator * allocator);
static uint32_t try_tokenize_Universe(const char *input, Token *result, const Allocator *allocator);
static uint32_t try_tokenize_Type(const char *input, Token *result, const Allocator *allocator);
static uint32_t try_pass_comment(const char *input, uint32_t *lineno, uint32_t *column);

#define fn_fall_through(len)                                                 \
  do {                                                                       \
    uint32_t length = tokenize_identifier(input - (len), result, allocator); \
    if (length == 0) {                                                       \
      result->type = SymGame_TOKEN_BAD_TOKEN;                                \
      result->length = length;                                               \
      result->value = 0;                                                     \
      return 0;                                                              \
    }                                                                        \
    return length;                                                           \
  } while (0)

inline uint32_t tokenize_number(const char * const input, Token * const result, const Allocator * const) {
  const char *pText = input;
  uint64_t value = 0;
  while (isDecDigital(pText)) {
    value = value * 10 + *(pText) - '0';
    pText ++;
  }
  result->type = SymGame_TOKEN_IDENTIFIER;
  result->value = (void *)value;
  result->length = pText - input;
  return result->length;
}
inline uint32_t tokenize_digits(const char * const input, Token * const result, const Allocator * const) {
  const char *pText = input;
  while (isDecDigital(pText)) { pText ++; }
  result->type = SymGame_TOKEN_IDENTIFIER;
  result->value = (void *)input;
  result->length = pText - input;
  return result->length;
}
inline uint32_t tokenize_identifier(const char * const input, Token * const result, const Allocator * const) {
  const char *pText = input;
  if (startswithLetter(pText)) {
    pText++;
  } else {
    result->length = pText - input;
    return 0;
  }
  while (true) {
    if (isIdentChar(pText)) { pText++; }
    else { break; }
  }
  const uint32_t len = pText - input;
  result->type = SymGame_TOKEN_IDENTIFIER;
  result->value = (void *)input;
  result->length = pText - input;
  return result->length;
}

inline uint32_t strcmp_o(const char *const str1, const char * const str2) {
  uint32_t i = 0;
  while (str1[i] && str2[i] && (str1[i] == str2[i])) { i++; }
  return i;
}

inline uint32_t try_tokenize_Universe(const char * const input, Token * const result, const Allocator * const allocator) {
  const char *pText = input;
  uint32_t len = strcmp_o(input, "Universe");
  if (len != lenof("Universe")) { fn_fall_through(0); }
  pText += len;
  len = tokenize_number(pText, result, allocator);
  if (!len) {
    result->type = SymGame_TOKEN_BAD_TOKEN;
    result->length = pText - input;
    return 0;
  }
  pText += len;
  result->type = SymGame_TOKEN_UNIVERSE;
  result->length = pText - input;
  return result->length;
}

inline uint32_t try_tokenize_Type(const char * const input, Token * const result, const Allocator * const allocator) {
  const char *pText = input;
  uint32_t len = strcmp_o(input, "Type");
  if (len != lenof("Type")) { fn_fall_through(0); }
  pText += len;
  len = tokenize_number(pText, result, allocator);
  if (!len) {
    result->type = SymGame_TOKEN_BAD_TOKEN;
    result->length = pText - input;
    return 0;
  }
  pText += len;
  result->type = SymGame_TOKEN_UNIVERSE;
  result->length = pText - input;
  return result->length;
}

uint32_t single_tokenize(const char * const input, Token * const result, const Allocator * const allocator) {
  if (!*input) {
    result->type = SymGame_TOKEN_TERMINATOR;
    result->value = nullptr;
    result->length = 0;
    return 0;
  }
  switch (*input) {
    case 'U': { return try_tokenize_Universe(input, result, allocator); }
    case 'T': { return try_tokenize_Type(input, result, allocator); }
    default: {}
  }
  uint32_t length;
  if (isDecDigital(input)) {
    length = tokenize_digits(input, result, allocator);
    return length;
  }
  length = tokenize_identifier(input, result, allocator);
  if (length > 0) { return length; }
  result->type = SymGame_TOKEN_BAD_TOKEN;
  result->value = nullptr;
  result->length = 0;
  return 0;
}

inline uint32_t try_pass_comment(const char * const input, uint32_t * const lineno, uint32_t * const column) {
  const char *pText = input + 1;
  if (*pText == '/') {
    do { pText++; } while (*pText != '\n');
  } else if (*pText == '*') {
    pText++;
    do {
      while (*pText != '*') {
        if (*pText == '\n') { (*lineno)++, *column = 1; }
        pText++;
      }
    } while (*(++pText) != '/');
    pText++;
  } else {
    return 0;
  }
  *column += pText - input;
  return pText - input;
}
uint32_t pass_space(const char * const input, uint32_t * const lineno, uint32_t * const column) {
  uint32_t l = lineno ? *lineno : 0;
  uint32_t c = column ? *column : 0;
  const char *pText = input;
  while (*pText) {
    switch (*pText) {
      case '\n': {
        l++;
        c = 1;
        break;
      }
      case '\f':
      case '\r':
      case ' ':
      case '\t': {
        c++;
        break;
      }
      case '/': {
        uint32_t passed = try_pass_comment(pText, &l, &c);
        if (passed) {
          pText += passed;
          continue;
        }
      }
      default: {
        goto __return;
      }
    }
    pText++;
  }
  __return:
    lineno ? *lineno = l : 0;
  column ? *column = c : 0;
  return pText - input;
}
