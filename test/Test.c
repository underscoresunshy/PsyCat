#define BOOTS_IMPLEMENTATION
#define BOOTS_DUMP_IGNORED
#include "Bootstrap.h"
#define PSYCAT_DUMP_IGNORED
#define PSYCAT_IMPLEMENTATION
#include "Dummy.h"

#include <assert.h>

#define TEST_ITERATIONS 100

#define FIRST_MALLOC_ITER (TEST_ITERATIONS / 4)
#define REALLOC_PAST_ITER (TEST_ITERATIONS / 2)

int main(int argc, char** argv)
{
    int* ptrs[TEST_ITERATIONS] = {0};

    int* ignored = PsyCat_Malloc(sizeof(int));
    PsyCat_IgnoreLeak(ignored);

    for (size_t i = 0; i < FIRST_MALLOC_ITER; i++)
    {
        ptrs[i] = PsyCat_Calloc(1, sizeof(int));
        assert(ptrs[i] != NULL);
    }

    for (size_t i = FIRST_MALLOC_ITER; i < TEST_ITERATIONS; i++)
    {
        ptrs[i] = PsyCat_Malloc(sizeof(int));
        assert(ptrs[i] != NULL);
    }

    for (size_t i = REALLOC_PAST_ITER; i < TEST_ITERATIONS; i++)
    {
        void* newPtr = PsyCat_Realloc(ptrs[i], sizeof(int) * 2);
        assert(newPtr != NULL);
        ptrs[i] = newPtr;
    }

    for (size_t i = 0; i < TEST_ITERATIONS; i++)
        PsyCat_Free(ptrs[i]);

    puts("PsyCat dump:");
    PsyCat_DumpMemoryLeaks(stderr);

    // This next line is required to not have bootstrap count the state of [ignored] as a leak of
    // PsyCat's internal functions. This is due to the hack-y nature of Dummy.h
    PsyCat_Free(ignored);

    // The leak we expect is for the internal structure of PsyCat, which sticks around until the
    // application dies.
    puts("\nBootstrap dump (we expect exactly one leak):");
    Boots_DumpMemoryLeaks(stderr);

    return 0;
}