#ifndef COSM_IR_AST_H
#define COSM_IR_AST_H

#include "util.h"

/* ( TOKENS ) */
typedef enum COSM_TokenTag {
	COSM_TOK_COMMA,
	COSM_TOK_EQUAL,
	COSM_TOK_ARROW,
	COSM_TOK_PAREN_OPEN,
	COSM_TOK_PAREN_CLOSE,
	COSM_TOK_BRACKET_OPEN,
	COSM_TOK_BRACKET_CLOSE,
	COSM_TOK_BRACE_OPEN,
	COSM_TOK_BRACE_CLOSE,

	COSM_TOK_ITEM,
	COSM_TOK_REGISTER,
	COSM_TOK_ATTRIBUTE,

	// types
	COSM_TOK_TY_INT,

	// instructions
	COSM_TOK_INSN_ADD,
	COSM_TOK_INSN_RET,
} COSM_TokenTag;

typedef struct COSM_Token {
	COSM_TokenTag tag;
	int offset;
	int size;
} COSM_Token;

static inline const char *cosm_tok_string(COSM_TokenTag tag)
{
	switch (tag) {
		case COSM_TOK_COMMA: return ",";
		case COSM_TOK_EQUAL: return "=";
		case COSM_TOK_ARROW: return "->";
		case COSM_TOK_PAREN_OPEN: return "(";
		case COSM_TOK_PAREN_CLOSE: return ")";
		case COSM_TOK_BRACKET_OPEN: return "[";
		case COSM_TOK_BRACKET_CLOSE: return "]";
		case COSM_TOK_BRACE_OPEN: return "{";
		case COSM_TOK_BRACE_CLOSE: return "}";
		case COSM_TOK_ITEM: return "@item";
		case COSM_TOK_REGISTER: return "%reg";
		case COSM_TOK_ATTRIBUTE: return "#attribute";
		case COSM_TOK_TY_INT: return "int";
		case COSM_TOK_INSN_ADD: return "add";
		case COSM_TOK_INSN_RET: return "ret";
	}
}

#endif
