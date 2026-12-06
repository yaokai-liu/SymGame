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
 * Filename: pattern.h
 * Creator: Yaokai Liu
 * Create Date: 2026-12-06
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#ifndef SYMGAME_PATTERN_H
#define SYMGAME_PATTERN_H

typedef bool cmatch_t(const char *);

bool isSign(const char *pText);
bool isDot(const char *pText);
bool isHexLetter(const char *pText);
bool isIdentChar(const char *pText);
bool isLetter(const char *pText);
bool isSeparator(const char *pText);
bool isExponer(const char *pText);
bool isDecmier(const char *pText);
bool isFloater(const char *pText);
bool isSigned(const char *pText);
bool isUnsigned(const char *pText);
bool isSizeHinter(const char *pText);
bool isHyphen(const char *pText);
bool isHexPrefix(const char *pText);
bool isDecPrefix(const char *pText);
bool isOctPrefix(const char *pText);
bool isBinPrefix(const char *pText);
bool isLAngleBracket(const char *pText);
bool isRAngleBracket(const char *pText);
bool isBinDigital(const char *pText);
bool isOctDigital(const char *pText);
bool isDecDigital(const char *pText);
bool isHexDigital(const char *pText);

#endif //SYMGAME_PATTERN_H
