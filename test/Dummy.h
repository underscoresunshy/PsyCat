#define malloc(size) Boots_Malloc(size)
#define calloc(num, size) Boots_Calloc(num, size)
#define realloc(ptr, newSize) Boots_Realloc(ptr, newSize)
#define free(ptr) Boots_Free(ptr)
#include "../PsyCat.h"
#undef malloc
#undef calloc
#undef realloc
#undef free