${license}

#include "token.h"
#include "generated/tokens.gen.h"
const uint32_t ${PREFIX}_TERMINALS[] = {
  ${terminals}
};

const char * ${PREFIX}_TERMINAL_STRINGS[] = {
  ${strings}
};

const uint32_t ${PREFIX}_TERMINAL_STRING_LENS[] = {
  ${string_lens}
};

const int32_t N_${PREFIX}_TERMINAL = sizeof(${PREFIX}_TERMINALS);
