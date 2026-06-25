#ifndef COSM_IR_PARSE_H
#define COSM_IR_PARSE_H

#include "token.h"
#include "util.h"

typedef struct COSM_IrContext {
	const char *src;
	int src_size;
	int cur_idx;
	int cur_tok_start;
	COSM_List(COSM_Token) toks;
} COSM_IrContext;

COSM_ERROR lex_text(COSM_IrContext *ctx);

#endif
