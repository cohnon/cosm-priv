#include "cosm.h"

#include "ir_parse.h"
#include <stdio.h>

#define COSM_MAGIC "\0cosycpu"

COSM_ERROR cosm_parse_text(const char *path, COSM_Program *out_prog)
{
	COSM_Error err;
	COSM_IrContext ctx = {
		.cur_idx = 0,
		.cur_tok_start = 0,
	};

	err = cosm_ls_init(100, &ctx.toks);
	if (err) return err;

	err = cosm_read_file(path, &ctx.src, &ctx.src_size);
	if (err) return err;

	err = lex_text(&ctx);
	if (err) return err;

	for (int i = 0; i < ctx.toks.len; i++) {
		printf("%s ", cosm_tok_string(ctx.toks.items[i].tag));
	}

	// err = parse_tokens(&ctx);
	// if (err) return err;
	
	*out_prog = (COSM_Program){0};

	return COSM_OK;
}
