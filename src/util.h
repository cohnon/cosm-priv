#ifndef COSM_UTIL_H
#define COSM_UTIL_H

#include <stdint.h>

typedef uint8_t U8;
typedef uint32_t U32;
typedef uint64_t U64;

/* ( List ) */
typedef struct List {
  U8 *ptr;
  U32 len, cap;
} List;

List list_init(U32 type_sz, U32 init_cap);
void list_deinit(List *ls);

void list_append(List *ls, U32 type_sz, void *ptr);
void *list_get(List *ls, U32 type_sz, U32 idx);

#endif
