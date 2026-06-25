#include "util.h"

#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <stdio.h>

COSM_ERROR cosm_read_file(const char *path, const char **out, int *out_size)
{
    struct stat st;
	FILE *f = fopen(path, "rb");
	if (f == NULL) return COSM_TRACE(COSM_ER_INTERNAL);

    fstat(fileno(f), &st);
    off_t size = st.st_size;

	char *ptr = malloc(size);
	if (ptr == NULL) return COSM_TRACE(COSM_ER_OUT_OF_MEMORY);
	
	long n_read = fread(ptr, 1, size, f);
	if (n_read != size) return COSM_TRACE(COSM_ER_INTERNAL);

	ptr[size] = '\0';

	*out = ptr;
	*out_size = size;

	return COSM_OK;
}

static COSM_ERROR cosm_ls_reserve(COSM_VoidList *ls, int item_size, int cap)
{
	if (cap <= ls->cap) return COSM_OK;

	void *ptr = realloc(ls->items, cap*item_size);
	if (ptr == NULL) {
		return COSM_TRACE(COSM_ER_OUT_OF_MEMORY);
	}
	ls->items = ptr;

	return COSM_OK;
}

COSM_ERROR cosm_ls_init__internal(int item_size, int init_cap, COSM_VoidList *out_ls)
{
	*out_ls = (COSM_VoidList){0};

	COSM_Error err = cosm_ls_reserve(out_ls, item_size, init_cap);
	if (err) return err;

	return COSM_OK;
}

COSM_ERROR cosm_ls_deinit(COSM_VoidList *ls)
{
	free(ls->items);
	*ls = (COSM_VoidList){0};

	return COSM_OK;
}

COSM_ERROR cosm_ls_append__internal(COSM_VoidList *ls, int item_size, const void *item)
{
	if (ls->len + 1 > ls->cap) {
		COSM_Error err = cosm_ls_reserve(ls, item_size, ls->cap * 2);
		if (err) return err;
	}

	memcpy((unsigned char *)ls->items + (ls->len*item_size), item, item_size);
	ls->len += 1;

	return COSM_OK;
}

