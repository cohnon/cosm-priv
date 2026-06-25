#include "ir_parse.h"

#include <iso646.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>

/* ( LEXER ) */
static char cur_char(COSM_IrContext *ctx) { return ctx->src[ctx->cur_idx]; }

static bool whitespace(COSM_IrContext *ctx)
{
	char c = cur_char(ctx);
	return (c == ' ') or (c == '\t') or (c == '\r') or (c == '\n');
}

static bool is_numeric(COSM_IrContext *ctx)
{
	char c = cur_char(ctx);
	return '0' <= c and c < '9';
}

static bool is_alpha(COSM_IrContext *ctx)
{
	char c = cur_char(ctx);
	return ('a' <= c and c <= 'z') or ('A' <= c and c <= 'Z') or (c == '_') or (c == '.');
}

static void skip_whitespace(COSM_IrContext *ctx)
{
	while (whitespace(ctx)) {
		ctx->cur_idx += 1;
	}
}

static void start_token(COSM_IrContext *ctx)
{
	ctx->cur_tok_start = ctx->cur_idx;
}

static COSM_ERROR end_token(COSM_IrContext *ctx, COSM_TokenTag tag)
{
	COSM_Token tok = {
		.tag = tag,
		.offset = ctx->cur_tok_start,
		.size = ctx->cur_idx - ctx->cur_tok_start,
	};
	COSM_Error err = cosm_ls_append(&ctx->toks, &tok);
	if (err) return err;

	return COSM_OK;
}

static COSM_ERROR end_keyword_token(COSM_IrContext *ctx)
{
	COSM_Token tok = {.offset = ctx->cur_tok_start};
	const char *val = &ctx->src[ctx->cur_tok_start];
	size_t val_len = ctx->cur_idx - ctx->cur_tok_start;

	#define KW_CMP(kw, t) if (strncmp(kw, val, sizeof(kw) > val_len ? sizeof(kw) : val_len)) { tok.tag = t; }
	KW_CMP("int", COSM_TOK_TY_INT)
	else KW_CMP("add", COSM_TOK_INSN_ADD)
	else KW_CMP("ret", COSM_TOK_INSN_RET)
	else return COSM_TRACE(COSM_ER_INTERNAL);

	COSM_Error err = cosm_ls_append(&ctx->toks, &tok);
	if (err) return err;

	return COSM_OK;
}

static COSM_ERROR lex_identifier(COSM_IrContext *ctx, COSM_TokenTag tag)
{
	bool backtick = 0;

	// skip prefix
	ctx->cur_idx += 1;

	if (cur_char(ctx) == '`') {
		backtick = 1;
		ctx->cur_idx += 1;
	}

	while ((not backtick and not whitespace(ctx)) or (backtick and cur_char(ctx) != '`')) {
		ctx->cur_idx += 1;
	}

	if (backtick) {
		ctx->cur_idx += 1;
	}

	COSM_Error err = end_token(ctx, tag);
	if (err) return err;

	return COSM_OK;
}

static COSM_ERROR lex_single(COSM_IrContext *ctx, COSM_TokenTag tag)
{
	ctx->cur_idx += 1;
	return end_token(ctx, tag);
}

COSM_ERROR lex_text(COSM_IrContext *ctx)
{
	COSM_Error err;

	while (ctx->cur_idx < ctx->src_size) {
		skip_whitespace(ctx);
		start_token(ctx);

		switch (cur_char(ctx)) {
		case '\0': return COSM_OK;

		// symbols
		case '=': err = lex_single(ctx, COSM_TOK_EQUAL); break;
		case ',': err = lex_single(ctx, COSM_TOK_COMMA); break;
		case '(': err = lex_single(ctx, COSM_TOK_PAREN_OPEN); break;
		case ')': err = lex_single(ctx, COSM_TOK_PAREN_CLOSE); break;
		case '{': err = lex_single(ctx, COSM_TOK_BRACE_OPEN); break;
		case '}': err = lex_single(ctx, COSM_TOK_BRACE_CLOSE); break;

		case '-': {
			ctx->cur_idx += 1;
			if (cur_char(ctx) != '>') {
				return COSM_TRACE(COSM_ER_INTERNAL);
			}
			ctx->cur_idx += 1;
			err = end_token(ctx, COSM_TOK_ARROW);
			break;
		}

		// identifiers
		case '@': err = lex_identifier(ctx, COSM_TOK_ITEM); break;
		case '%': err = lex_identifier(ctx, COSM_TOK_REGISTER); break;
		case '#': err = lex_identifier(ctx, COSM_TOK_ATTRIBUTE); break;

		default:
			if (not is_alpha(ctx)) {
				printf("NO ALPHA: %d %d", cur_char(ctx), ctx->cur_idx);
				return COSM_TRACE(COSM_ER_INTERNAL);
			}

			while (is_alpha(ctx) or is_numeric(ctx)) {
				ctx->cur_idx += 1;
			}

			err = end_keyword_token(ctx);
			break;
		}

		if (err) return err;
	}

	return COSM_OK;
}
