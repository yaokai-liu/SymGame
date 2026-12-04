${license}

#ifndef ${PROJECT_NAME}_RULES_H
#define ${PROJECT_NAME}_RULES_H

#include "SymGame/target.h"
#include "SymGame/context.h"

typedef void *fn_${prefix}_reduce(Token argv[], SymGameContext *, ErrInfo *, const Allocator *);

typedef enum ${PREFIX}_PRODUCT_RULE_ENUM {
  ${enum_reduces}
} ${Prefix}_rule_enum;

extern fn_${prefix}_reduce * const ${PREFIX}_PRODUCTS[];

${reduces}

#endif  // ${PROJECT_NAME}_RULES_H
