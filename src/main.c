#include <stdio.h>
#include <stdlib.h>

#include "cosm.h"

int main(int argc, char **argv)
{
	if (argc != 2) {
		printf("usage: %s <input>\n", argv[0]);
		return EXIT_FAILURE;
	}

	COSM_Program prog;
	char *path = argv[1];

	COSM_Error err = cosm_parse_text(path, &prog);
	if (err) {
		printf("failed to parse cosm-ir: %s\n", cosm_err_string(err));
	}

	return EXIT_SUCCESS;
}
