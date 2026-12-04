${license}

#ifndef ${PROJECT_NAME}_ACTION_TABLE_GEN_H
#define ${PROJECT_NAME}_ACTION_TABLE_GEN_H

#include <stdint.h>

typedef enum ${PREFIX}_STATE_ENUM {
  ${state_enum}
} ${Prefix}_state_enum;

const struct grammar_action *getParseAction(uint32_t index, uint32_t ahead);

uint32_t parseJumpState(uint32_t index, uint32_t current);

uint32_t getParseStateCurrentTokenType(int32_t state);

#endif  // ${PROJECT_NAME}_ACTION_TABLE_GEN_H