#ifndef COSM_H
#define COSM_H

#include "util.h"

/* ( TYPES ) */
typedef enum COSM_TypeTag {
	COSM_TYPE_UNIT,
	COSM_TYPE_INT,
	COSM_TYPE_FUNCTION,
} COSM_TypeTag;

typedef struct COSM_Type {
	COSM_TypeTag tag;
	union {
		long ref;
	};
} COSM_Type;

/* ( INSTRUCTIONS ) */
typedef struct COSM_Label {
	char *name;
	int offset;
} COSM_Label;

typedef enum COSM_InsnTag {
	COSM_INSN_RET,
	COSM_INSN_ADD_OVFL,
} COSM_InsnTag;

typedef struct COSM_Insn {
	COSM_InsnTag tag;
	char *name;
	struct COSM_Insn *args[2];
} COSM_Insn;

/* ( FUNCTIONS ) */
typedef struct COSM_FuncParam {
	char *name;
	COSM_Type type;
} COSM_FuncParam;

typedef struct COSM_FuncSignature {
	COSM_List(COSM_FuncParam) in;
	COSM_List(COSM_FuncParam) out;
} COSM_FuncSignature;

typedef struct COSM_Func {
	char *name;
	COSM_FuncSignature sig;
	COSM_List(COSM_Insn) insns;
	COSM_List(COSM_Label) labels;
} COSM_Func;

/* ( PROGRAM ) */
typedef struct COSM_Program {
	COSM_List(COSM_Func *) funcs;
} COSM_Program;

/* ( API ) */
COSM_ERROR cosm_parse_text(const char *path, COSM_Program *out_prog);
COSM_ERROR cosm_parse_prog(const char *path, COSM_Program *out_prog);
COSM_ERROR cosm_verify(COSM_Program *prog);
COSM_ERROR cosm_run(COSM_Program *prog);

#endif
