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
 * Filename: action.h
 * Creator: Yaokai Liu
 * Create Date: 2026-11-29
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/

#ifndef SYMGAME_ACTION_H
#define SYMGAME_ACTION_H

#include <stdint.h>

typedef enum : uint8_t {
  SymGame_action_reject = 0,
  SymGame_action_stack = 1,
  SymGame_action_reduce = 2
} SymGame_state_action_enum;

typedef struct state state;
struct grammar_action {
  SymGame_state_action_enum action : 4;
  // if action
  //    is reduce:     count of tokens to eliminate, rule's argument count
  // otherwise:     0
  uint8_t count : 4;
  // if action
  //    is reduce:     index of type of the result token
  // otherwise:     0
  uint8_t type;
  // if action
  //    is reduce:     index of the rule to implay
  //    is stack:      index of the next state
  // otherwise:     0
  const uint16_t offset;
};

#endif //SYMGAME_ACTION_H
