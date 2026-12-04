${license}

#ifndef ${PROJECT_NAME}_TOKENS_H
#define ${PROJECT_NAME}_TOKENS_H
#include <stdint.h>

typedef enum ${PREFIX}_TOKEN_TYPE_ENUM: uint32_t {
  ${enums},
  ${Prefix}_TOKEN_PLACE_HOLDER,
  ${Prefix}_MAX_TOTAL_TOKEN,
  ${Prefix}_TOKEN_BAD_TOKEN = UINT32_MAX
} ${Prefix}_token_enum;

extern const char *${PREFIX}_TOKEN_NAMES[];
#endif  // ${PROJECT_NAME}_TOKENS_H
