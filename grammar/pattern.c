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
 * Module Name: grammar
 * Filename: pattern.c
 * Creator: Yaokai Liu
 * Create Date: 2026-12-06
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#include "pattern.h"

inline bool isSign(const char *pText)           { return  ((*(pText) == '-') || (*(pText) == '+')); }
inline bool isDot(const char *pText)            { return  ((*(pText) == '.')); }
inline bool isHexLetter(const char *pText)      { return  (('a' <= *(pText) && *(pText) <= 'f') || ('A' <= *(pText) && *(pText) <= 'F')); }
inline bool isIdentChar(const char *pText)      { return  (isLetter(pText) || isDecDigital(pText) || (*(pText) == '_')); }
inline bool isLetter(const char *pText) { return  (('a' <= *(pText) && *(pText) <= 'z') || ('A' <= *(pText) && *(pText) <= 'Z')); }
inline bool isSeparator(const char *pText)      { return  (*(pText) == '\'' || *(pText) == '_'); }
inline bool isExponer(const char *pText)        { return  (*(pText) == 'e' || *(pText) == 'E' || *(pText) == 'p' || *(pText) == 'P'); }
inline bool isDecmier(const char *pText)        { return  (*(pText) == 'd' || *(pText) == 'D'); }
inline bool isFloater(const char *pText)        { return  (*(pText) == 'f' || *(pText) == 'F' || *(pText) == 'g' || *(pText) == 'G'); }
inline bool isSigned(const char *pText)         { return  (*(pText) == 's' || *(pText) == 'S'); }
inline bool isUnsigned(const char *pText)       { return  (*(pText) == 'u' || *(pText) == 'U'); }
inline bool isSizeHinter(const char *pText)     { return  (*(pText) == 'l' || *(pText) == 'L'); }
inline bool isHyphen(const char *pText)         { return  (*(pText) == '-' || *(pText) == '_'); }
inline bool isHexPrefix(const char *pText)      { return  (*(pText) == 'x' || *(pText) == 'X'); }
inline bool isDecPrefix(const char *pText)      { return  (*(pText) == 'd' || *(pText) == 'D'); }
inline bool isOctPrefix(const char *pText)      { return  (*(pText) == 'o' || *(pText) == 'O'); }
inline bool isBinPrefix(const char *pText)      { return  (*(pText) == 'b' || *(pText) == 'B'); }
inline bool isLAngleBracket(const char *pText)  { return  (*(pText) == '<'); }
inline bool isRAngleBracket(const char *pText)  { return  (*(pText) == '>'); }
inline bool isBinDigital(const char *pText)     { return  (('0' == *(pText) || *(pText) == '1')); }
inline bool isOctDigital(const char *pText)     { return  (('0' <= *(pText) && *(pText) <= '7')); }
inline bool isDecDigital(const char *pText)     { return  (('0' <= *(pText) && *(pText) <= '9')); }
inline bool isHexDigital(const char *pText)     { return  (isDecDigital(pText) || isHexLetter(pText)); }
