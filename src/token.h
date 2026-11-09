#ifndef COSM_TOKEN_H
#define COSM_TOKEN_H

typedef enum TokenTag {
  COSM_TOK_STAR,
  COSM_TOK_HINT,
	COSM_TOK_COMMA,
	COSM_TOK_EQUAL,
	COSM_TOK_SLASH,
	COSM_TOK_ARROW,
	COSM_TOK_PAREN_OPEN,
	COSM_TOK_PAREN_CLOSE,
	COSM_TOK_BRACKET_OPEN,
	COSM_TOK_BRACKET_CLOSE,
	COSM_TOK_BRACE_OPEN,
	COSM_TOK_BRACE_CLOSE,

	COSM_TOK_ITEM,
	COSM_TOK_NAME,

	// keywords
	COSM_TOK_IMPORT,
	COSM_TOK_EXPORT,

	COSM_TOK_TYPE_UNIT,
	COSM_TOK_TYPE_INT,

	COSM_TOK_INSN_ADD,
	COSM_TOK_INSN_SUB,
	COSM_TOK_INSN_CALL,
	COSM_TOK_INSN_GET,
	COSM_TOK_INSN_GET_REF,
	COSM_TOK_INSN_SET,
	COSM_TOK_INSN_RET,
} TokenTag;

typedef struct Token {
	TokenTag tag;
	int offset;
	int size;
} Token;

static inline const char *cosm_tok_string(TokenTag tag)
{
	switch (tag) {
	  case COSM_TOK_STAR: return "*";
	  case COSM_TOK_HINT: return "?";
		case COSM_TOK_COMMA: return ",";
		case COSM_TOK_EQUAL: return "=";
	  case COSM_TOK_SLASH: return "/";
		case COSM_TOK_ARROW: return "->";
		case COSM_TOK_PAREN_OPEN: return "(";
		case COSM_TOK_PAREN_CLOSE: return ")";
		case COSM_TOK_BRACKET_OPEN: return "[";
		case COSM_TOK_BRACKET_CLOSE: return "]";
		case COSM_TOK_BRACE_OPEN: return "{";
		case COSM_TOK_BRACE_CLOSE: return "}";
		case COSM_TOK_ITEM: return "@item";
		case COSM_TOK_NAME: return "%name";
		case COSM_TOK_IMPORT: return "import";
		case COSM_TOK_EXPORT: return "export";
		case COSM_TOK_TYPE_UNIT: return "unit";
		case COSM_TOK_TYPE_INT: return "int";
		case COSM_TOK_INSN_ADD: return "add";
		case COSM_TOK_INSN_SUB: return "sub";
		case COSM_TOK_INSN_GET: return "get";
		case COSM_TOK_INSN_GET_REF: return "get.ref";
		case COSM_TOK_INSN_SET: return "set";
		case COSM_TOK_INSN_RET: return "ret";
	}
}

#endif
