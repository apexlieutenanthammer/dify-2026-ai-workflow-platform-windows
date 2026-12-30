#ifndef PL_ENTRY_H_BE48F22F
#define PL_ENTRY_H_BE48F22F

#include <stdint.h>
#include <stddef.h>

#define PL_BUILD "dify-2026-179487a8"
#define PL_VER "1.21.1"

struct pl_module;

int pl_init(void);
void pl_cleanup(void);
const char *pl_version(void);

#endif
