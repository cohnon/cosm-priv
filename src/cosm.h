#ifndef COSM_H
#define COSM_H

typedef struct cm_module cm_Module;

typedef int cm_TypeID;
typedef int cm_VariableID;
typedef int cm_FunctionID;
typedef int cm_BlockID;
typedef int cm_ValueID;

cm_Module *cm_module_init();
void cm_module_deinit(cm_Module *mod);

/* ( Types ) */
typedef enum {
  CM_TYPE_NIL = 0,
  CM_TYPE_INT,
} cm_TypeTag;

cm_TypeID cm_type_tup(cm_Module *mod);
void cm_type_body(cm_Module *mod, cm_TypeID ty, cm_TypeID body[], int body_len);

cm_TypeID cm_type_fn(cm_Module *mod, cm_TypeID in, cm_TypeID out);

/* ( Variables ) */
cm_VariableID cm_variable_create(cm_Module *mod, char *sym, cm_TypeID ty);

/* ( Functions ) */
cm_FunctionID cm_function_create(cm_Module *mod, char *sym, cm_TypeID ty);
cm_BlockID cm_block_create(cm_Module *mod, cm_FunctionID fn);

/* ( Instructions ) */
typedef enum {
  CM_INSN_ADD,
} cm_InsnTag;

cm_ValueID cm_instruction_insert(cm_Module *mod, cm_BlockID blk, cm_InsnTag insn, cm_ValueID op0, cm_ValueID op1);

#endif
