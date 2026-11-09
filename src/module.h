#ifndef COSM_MODULE_H
#define COSM_MODULE_H

#include "util.h"

typedef enum TypeTag {
  COSM_TYPE_UNIT,  // unit
  COSM_TYPE_INT,   // int
  COSM_TYPE_FUNC,  // T0 -> T1
  COSM_TYPE_ARR,   // [N]T
  COSM_TYPE_SLC,   // []T
  COSM_TYPE_PTR,   // *T
  COSM_TYPE_OPT,   // ?T
  COSM_TYPE_TUP,   // (T0, T1, ..)
  COSM_TYPE_TYPE,  // type
  COSM_TYPE_PARAM, // %T
} TypeTag;

typedef struct Type {
  TypeTag tag;
  U32 data;
} Type;

typedef enum InsnTag {
  COSM_INSN_ADD, // add (%r0, %r1)
  COSM_INSN_SUB, // sub (%r0, %r1)
  COSM_INSN_CALL, // @fn %r
  COSM_INSN_GET, // get %r %n
  COSM_INSN_GET_REF, // get.ref %r %n
  COSM_INSN_SET, // set %r %val
  COSM_INSN_RET, // ret %r
} InsnTag;

typedef struct Insn {
  InsnTag tag;
  U32 data[2];
} Insn;

typedef enum Visibility {
  COSM_VIS_INTERNAL,
  COSM_VIS_EXPORT,
  COSM_VIS_IMPORT,
} Visibility;

typedef enum ItemTag {
  COSM_ITEM_FUNC,
  COSM_ITEM_VAR,
  COSM_ITEM_TYPE,
} ItemTag;

typedef struct Item {
  U8 tag : 6;
  U8 vis : 2;
  union {
    struct { U32 name[2]; } import;
    struct { U32 name; U32 val; };
  };
} Item;

typedef struct Module {
  U32 name;

  List imports;
  List exports;

  // pools
  List types;
  List funcs;
  List vars;
  List insns;
  List rodata;
  List strings;
} Module;

#endif
