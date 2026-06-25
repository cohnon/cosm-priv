#ifndef COSM_UTIL_H
#define COSM_UTIL_H

/* ( ERROR ) */
typedef enum COSM_Error {
	COSM_OK,

	COSM_ER_INTERNAL,
	COSM_ER_OUT_OF_MEMORY,
} COSM_Error;

static inline const char *cosm_err_string(COSM_Error err)
{
	switch (err) {
	case COSM_OK: return "ok";
	case COSM_ER_INTERNAL: return "internal error";
	case COSM_ER_OUT_OF_MEMORY: return "out of memory";
	}
}

#define COSM_ERROR __attribute__((warn_unused_result)) COSM_Error
#define COSM_TRACE(err) ({ \
	printf("[%s:%d] %s\n", __FUNCTION__, __LINE__, cosm_err_string(err)); \
	err; \
})

/* ( FILE ) */
COSM_ERROR cosm_read_file(const char *path, const char **out, int *out_size);

/* ( LIST ) */
#define COSM_List(T) \
	struct { \
		T *items; \
		int len, cap; \
	}

typedef COSM_List(void) COSM_VoidList;

COSM_ERROR cosm_ls_init__internal(int item_size, int init_cap, COSM_VoidList *out_ls);
COSM_ERROR cosm_ls_deinit(COSM_VoidList *ls);
COSM_ERROR cosm_ls_append__internal(COSM_VoidList *ls, int item_size, const void *item);

#define cosm_ls_init(init_cap, out_ls) cosm_ls_init__internal(sizeof(*(out_ls)->items), init_cap, (COSM_VoidList *)(out_ls));
#define cosm_ls_append(ls, item) \
	({ \
		typeof(*(ls)->items) *new = (item); \
		cosm_ls_append__internal((COSM_VoidList *)ls, sizeof(*(ls)->items), new); \
	})

#endif
