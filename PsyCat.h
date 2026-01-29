// See bottom of file for license info

#ifndef PSYCAT_H
#define PSYCAT_H

/*---------------------------------------------------------------------------------------------*//*

    REMARKS:
        - Comments in square braces ([ and ]) are code snippets from here on out.
        - Internal implementation functions, which would be "private" in a proper module system
        or [static], are suffixed with an underscore (_) to denote they are not to be called by the
        library user. They can still be called, but I will be miffed.
        - Function-like macros are used to automatically supply arguments in this library
        frequently. These public macros have comments which show the types of the macro's arguments
        and the return type, in addition to the documentation comments.
        - Contributors, *please* uphold these conventions

    TO USE:
        [#define PSYCAT_IMPLEMENTATION] before including this file in *one* C or C++ file.
        Example:
        [
            #include ...
            #define PSYCAT_IMPLEMENTATION
            #include "PsyCat.h"
            ...
        ]

    CUSTOMIZATION:
        To customize the library, it is suggested that PsyCat.h is wrapped with the custom 
        parameters in a seperate header file.
        Example:
        [
            #ifndef MY_PSYCAT_WRAPPER
            #define MY_PSYCAT_WRAPPER
            #include "MyErrorSystem.h"
            #define PSYCAT_PANIC(psyCat_Errno) MyHandleErrno(psyCat_Errno);
            #include "PsyCat.h"
            #endif
        ]

        To customize PsyCat.h, a programmer may [#define] one of the following macros before
        including the file:
        - [PSYCAT_PANIC(psyCat_Errno)]: When encountering an error, this macro will be envoked.
        The argument [psyCat_Errno] is the errno resulting from the error.
            - default: [exit(psyCat_Errno);]
        - [PSYCAT_DUMP_IGNORED]: [PsyCat_DumpMemoryLeaks(psyCat_OutputStream)] will print out
        ignored allocations, with an added marker indicating they were ignored.
            - default: not defined
        - [PSYCAT_STATIC]: All functions will be made [static].
            - default: not defined

    VERSION HISTORY:
        v1.0.2 (29/1/26): Added section to README.md discussing MakeBootstrap.py and testing
            PsyCat, as well as miscellanious punctuation, a CMake version number, and rebuilding 
            Bootstrap.h.
        v1.0.1 (28/1/26): Added missing README.md, fix gramatical errors.
        v1.0.0 (28/12/25): First release, first test cases written.

*//*---------------------------------------------------------------------------------------------*/


// TODO: This banner is not idiot (me) proof
/*!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!*/
/*!!!!!! IF CHANGING FUNCTION ANNOTATIONS, ALSO CHANGE THE CORRESPONDING MACRO ANNOTATIONS !!!!!!*/
/*!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!*/

// Macro customization

#ifndef PSYCAT_VERSION_CSTRING
    // Last update: (29/1/26)
#   define PSYCAT_VERSION_MAJOR 1
    // Last update: (29/1/26)
#   define PSYCAT_VERSION_MINOR 0
    // Last update: (29/1/26)
#   define PSYCAT_VERSION_REVISION 2

#   define PSYCAT_STRINGIFY_(str) #str
#   define PSYCAT_STRINGIFY_MACRO_(token) PSYCAT_STRINGIFY_(token)

    // Last update: (29/1/26)
#   define PSYCAT_VERSION_CSTRING "v" PSYCAT_STRINGIFY_MACRO_(PSYCAT_VERSION_MAJOR) "." PSYCAT_STRINGIFY_MACRO_(PSYCAT_VERSION_MINOR)  "." PSYCAT_STRINGIFY_MACRO_(PSYCAT_VERSION_REVISION) 
#endif

#ifndef PSYCAT_DEF_
#   ifdef PSYCAT_STATIC
#       define PSYCAT_DEF_ static
#   else
#       define PSYCAT_DEF_ extern
#   endif
#endif

#ifdef _MSC_VER
#   define PSYCAT_FORCE_INLINE_ __forceinline
#else
#   define PSYCAT_FORCE_INLINE_ inline __attribute__((always_inline))
#endif

#ifndef PSYCAT_PANIC
    // Passes the [errno] of the failed error, or [ENOMEM] if there is no available memory
#   define PSYCAT_PANIC(psyCat_Errno) exit(psyCat_Errno);
#endif

// Declaration

#ifdef __cplusplus
extern "C" {
#endif

#include <inttypes.h>
#include <stdio.h>

#ifdef _DEBUG
    // These macros are made to compress two function definitions into one. This is done to prevent
    // updating the annotation for a function but not the annotation of the other version. 
    // [PSYCAT_DEBUG_INFO_ARGUMENTS_] is used to declare the internal functions dependent on 
    // [_DEBUG]
#   define PSYCAT_DEBUG_INFO_ARGUMENTS_ , const char* file, int line
    // [PSYCAT_DEBUG_INFO_VALUES_] is used for the macros which are used to call the internal
    // functions, also dependent on [_DEBUG]
#   define PSYCAT_DEBUG_INFO_VALUES_ , __FILE__, __LINE__

    // Dump logs of all instances of [PsyCat_Malloc(size_t)] and [PsyCat_Calloc(size_t)] being
    // called without the memory being freed by [PsyCat_Free(void*)]
    // Types:
    // - [psyCat_OutputStream]: FILE* const
    // Return type: void
#   define PsyCat_DumpMemoryLeaks(psyCat_OutputStream) PsyCat_DumpMemoryLeaks_  \
    (                                                                           \
        (psyCat_OutputStream)                                                   \
    )

    // Internal function, use [PsyCat_DumpMemoryLeaks(stream)] macro instead.
    PSYCAT_DEF_ void PsyCat_DumpMemoryLeaks_(FILE* const outputStream);

    // Mark a memory as not having "leaked," useful for cases where the OS will clean up your
    // mess for you. You dirty little programmer, you!
    // Types:
    // - [psyCat_Memory]: void*
    // Return type: void
#   define PsyCat_IgnoreLeak(psyCat_Memory) PsyCat_IgnoreLeak_((psyCat_Memory))

    // Internal function, use [PsyCat_IgnoreLeak_(memory)] macro instead.
    PSYCAT_DEF_ void PsyCat_IgnoreLeak_(void* memory);
#else
#   define PSYCAT_DEBUG_INFO_ARGUMENTS_
#   define PSYCAT_DEBUG_INFO_VALUES_

    // Nothing when not in [_DEBUG]
#   define PsyCat_DumpMemoryLeaks(psyCat_OutputStream)

    // Nothing when not in [_DEBUG]
#   define PsyCat_IgnoreLeak(psyCat_Memory)
#endif

// Allocate [psyCat_Bytes] amount of memory
// NOTE: ANYTHING ALLOCATED WITH [PsyCat_Malloc] MUST BE REALLOCATED WITH [PsyCat_Realloc] AND
// FREED WITH [PsyCat_Free], OR THE MEMORY LEAK CHECKING BREAKS.
// Types:
// - [psyCat_Bytes]: size_t
// Return type: void*
#define PsyCat_Malloc(psyCat_Bytes) PsyCat_Malloc_((psyCat_Bytes) PSYCAT_DEBUG_INFO_VALUES_)

// Internal function, use [PsyCat_Malloc(bytes)] macro instead.
PSYCAT_DEF_ void* PsyCat_Malloc_(size_t bytes PSYCAT_DEBUG_INFO_ARGUMENTS_);

// PsyCat_Free [memory] from the heap and set [memory] to be a NULL pointer
PSYCAT_DEF_ void PsyCat_Free(void* memory);

// Reallocate [psyCat_Memory] to be a size of [psyCat_Bytes]
// Types:
// - [psyCat_Memory]: void*
// - [psyCat_Bytes]: size_t
// Return type: void
#define PsyCat_Realloc(psyCat_Memory, psyCat_Bytes) PsyCat_Realloc_ \
(                                                                   \
    (psyCat_Memory),                                                \
    (psyCat_Bytes)                                                  \
    PSYCAT_DEBUG_INFO_VALUES_                                       \
)

// Internal function, use [PsyCat_Reallocate(memory, bytes)] macro instead.
PSYCAT_DEF_ void* PsyCat_Realloc_(void* memory, size_t bytes PSYCAT_DEBUG_INFO_ARGUMENTS_);

// Contiguously allocate [psyCat_Num] blocks of size [psyCat_Size], set all memory to be 0
// NOTE: ANYTHING ALLOCATED WITH [PsyCat_Malloc] MUST BE REALLOCATED WITH [PsyCat_Realloc] AND
// FREED WITH [PsyCat_Free], OR THE MEMORY LEAK CHECKING BREAKS.
// Types:
// - [psyCat_Num]: size_t
// - [psyCat_Size]: size_t
// Return type: void*
#define PsyCat_Calloc(psyCat_Num, psyCat_Size) PsyCat_Calloc_   \
(                                                               \
    (psyCat_Num),                                               \
    (psyCat_Size)                                               \
    PSYCAT_DEBUG_INFO_VALUES_                                   \
)

/// Internal function, use [PsyCat_Calloc(bytes)] macro instead.
PSYCAT_DEF_ void* PsyCat_Calloc_(size_t num, size_t size PSYCAT_DEBUG_INFO_ARGUMENTS_);

#ifdef __cplusplus
}
#endif

#endif

// Implementation

#ifdef PSYCAT_IMPLEMENTATION
#include <errno.h>
#include <stdlib.h>
#include <string.h>

#ifdef _DEBUG
    typedef struct PsyCat_MemoryInstance_s_
    {
        char* file;
        int ignored;
        int line;
    } PsyCat_MemoryInstance_;

    PSYCAT_DEF_ PsyCat_MemoryInstance_ PsyCat_Construct_MemoryInstance_
    (
        const char* file, 
        int ignored,
        int line
    )
    {
        PsyCat_MemoryInstance_ mi = { 0 };

        const size_t fileLength = strnlen_s(file, _MAX_PATH);
        const size_t fileSizeBytes = sizeof *mi.file * (fileLength + 1);
        mi.file = malloc(fileSizeBytes);
        if (mi.file == NULL)
            PSYCAT_PANIC(ENOMEM)

        mi.file[fileLength] = '\0';

        errno_t e = strncpy_s(mi.file, fileSizeBytes, file, fileLength);
        if (e != 0)
            PSYCAT_PANIC(e);

        mi.ignored = ignored;
        mi.line = line;

        return mi;
    }

    PSYCAT_DEF_ void PsyCat_Destruct_MemoryInstance_(PsyCat_MemoryInstance_* mi)
    {
        free(mi->file);
        mi->file = NULL;
    }

    typedef struct PsyCat_Allocation_s_
    {
        void* key;
        PsyCat_MemoryInstance_ value;
        struct PsyCat_Allocation_s_* next, * prev;
    } PsyCat_Allocation_;

    PSYCAT_DEF_ PsyCat_Allocation_* PsyCat_New_Allocation_(void* key, PsyCat_MemoryInstance_ value)
    {
        PsyCat_Allocation_* result = malloc(sizeof *result);
        if (result == NULL)
            PSYCAT_PANIC(ENOMEM)

        result->key = key;
        result->value = value;
        result->next = NULL;
        result->prev = NULL;
        return result;
    }

    PSYCAT_DEF_ void PsyCat_Delete_Allocation_(PsyCat_Allocation_* a)
    {
        a->key = NULL;
        PsyCat_Destruct_MemoryInstance_(&a->value);
        a->next = NULL;
        a->prev = NULL;
        free(a);
        a = NULL;
    }

    PSYCAT_DEF_ void PsyCat_FreeAllocationList_(PsyCat_Allocation_* node)
    {
        // Backtrack to start (sanity)
        PsyCat_Allocation_* iterator = node;
        while (node->prev != NULL)
            node = node->prev;

        while (iterator != NULL)
        {
            PsyCat_Allocation_* prev = iterator;
            iterator = iterator->next;
            PsyCat_Delete_Allocation_(prev);
        }
    }

    // Implementation by Austin Appleby (https://github.com/aappleby/smhasher)
    PSYCAT_DEF_ PSYCAT_FORCE_INLINE_ uint64_t PsyCat_MurmerHash3Mix_(uint64_t k)
    {
        k ^= k >> 33;
        k *= 0xff51afd7ed558ccdllu;
        k ^= k >> 33;
        k *= 0xc4ceb9fe1a85ec53llu;
        k ^= k >> 33;

        return k;
    }

    struct PsyCat_AllocationHashtable_s_
    {
        int initialized;
        PsyCat_Allocation_** data;
        size_t usedAllocations, size;
    } psyCat_allocations_ = { 0 };

#   define PSYCAT_ALLOCATION_HASHTABLE_DEFAULT_SIZE_ 16

    PSYCAT_DEF_ void PsyCat_DumpMemoryLeaks_(FILE* const outputStream)
    {
        for (size_t i = 0; i < psyCat_allocations_.size; i++)
        {
            PsyCat_Allocation_* iterator = psyCat_allocations_.data[i];
            
            while (iterator != NULL)
            {
#               ifndef PSYCAT_DUMP_IGNORED
                if (iterator->value.ignored)
                {
                    iterator = iterator->next;
                    continue;
                }
#               endif

                _set_errno(0);
                int res = fprintf_s
                (
                    outputStream,
                    "MEMORY LEAK: in %s on line %i (Address %p)%s\n",
                    iterator->value.file, 
                    iterator->value.line,
                    iterator->key,
                    iterator->value.ignored ? " [IGNORED]." : "."
                );
                errno_t e = errno;
                if (res < 0)
                {
                    fputs("Failed to dump memory leaks.\n", outputStream);
                    PSYCAT_PANIC(e)
                }

                iterator = iterator->next;
            }
        }
    }

    PSYCAT_DEF_ void PsyCat_InsertInto_AllocationHashtable_s_
    (
        struct PsyCat_AllocationHashtable_s_* ah,
        void* memory,
        const char* file,
        int ignored,
        int line
    );

    static_assert
    (
        sizeof(void*) == sizeof(uint64_t), 
        "PsyCat expects [void*] to be the same size as [uint64_t]. Please redefine."
    );
    PSYCAT_DEF_ PSYCAT_FORCE_INLINE_ uint64_t PsyCat_FindBucket_AllocationHashtable_s_
    (
        struct PsyCat_AllocationHashtable_s_* ah, 
        void* ptr
    )
    {
        return PsyCat_MurmerHash3Mix_((uint64_t)ptr) % ah->size;
    }

    PSYCAT_DEF_ void PsyCat_Grow_AllocationHashtable_s_(struct PsyCat_AllocationHashtable_s_* ah)
    {
        const size_t newSize = (PSYCAT_ALLOCATION_HASHTABLE_DEFAULT_SIZE_ > ah->size * 2)
            ? PSYCAT_ALLOCATION_HASHTABLE_DEFAULT_SIZE_
            : ah->size * 2;

        struct PsyCat_AllocationHashtable_s_ newAH = { 0 };

        const size_t newSizeBytes = sizeof * newAH.data * newSize;
        newAH.data = malloc(newSizeBytes);
        if (newAH.data == NULL)
            PSYCAT_PANIC(ENOMEM)

        if (memset(newAH.data, 0, newSizeBytes) == NULL)
            PSYCAT_PANIC(EINVAL)

        newAH.usedAllocations = 0;
        newAH.size = newSize;
        newAH.initialized = 1;

        for (size_t i = 0; i < ah->size; i++)
        {
            PsyCat_Allocation_* iterator = ah->data[i];

            if (iterator == NULL)
                continue;

            while (iterator != NULL)
            {
                PsyCat_InsertInto_AllocationHashtable_s_
                (
                    &newAH,
                    iterator->key,
                    iterator->value.file,
                    iterator->value.ignored,
                    iterator->value.line
                );
                iterator = iterator->next;
            }

            PsyCat_FreeAllocationList_(ah->data[i]);
        }

        free(ah->data);
        ah->data = NULL;

        *ah = newAH;
    }

    PSYCAT_DEF_ void PsyCat_InitializeAllocations_(void)
    {
        const size_t dataSizeBytes = sizeof *psyCat_allocations_.data
            * PSYCAT_ALLOCATION_HASHTABLE_DEFAULT_SIZE_;
        psyCat_allocations_.data = malloc(dataSizeBytes);
        if (psyCat_allocations_.data == NULL)
            PSYCAT_PANIC(ENOMEM)

        if (memset(psyCat_allocations_.data, 0, dataSizeBytes) == NULL)
            PSYCAT_PANIC(EINVAL)

        psyCat_allocations_.usedAllocations = 0;
        psyCat_allocations_.size = PSYCAT_ALLOCATION_HASHTABLE_DEFAULT_SIZE_;
        psyCat_allocations_.initialized = 1;
    }

    PSYCAT_DEF_ void PsyCat_InsertMemoryInstance_
    (
        void* memory,
        const char* file, 
        int ignored, 
        int line
    )
    {
        if (!psyCat_allocations_.initialized)
            PsyCat_InitializeAllocations_();

        PsyCat_InsertInto_AllocationHashtable_s_(&psyCat_allocations_, memory, file, ignored, line);
    }

    PSYCAT_DEF_ void PsyCat_InsertInto_AllocationHashtable_s_
    (
        struct PsyCat_AllocationHashtable_s_* ah,
        void* memory,
        const char* file,
        int ignored,
        int line
    )
    {
        if ((double)ah->usedAllocations / (double)ah->size >= 0.5)
            PsyCat_Grow_AllocationHashtable_s_(ah);

        PsyCat_Allocation_* newAllocation = PsyCat_New_Allocation_
        (
            memory,
            PsyCat_Construct_MemoryInstance_(file, ignored, line)
        );

        const size_t bucketIndex = PsyCat_FindBucket_AllocationHashtable_s_
        (
            ah,
            memory
        );

        if (ah->data[bucketIndex] == NULL)
            ah->data[bucketIndex] = newAllocation;
        else
        {
            newAllocation->next = ah->data[bucketIndex];
            ah->data[bucketIndex]->prev = newAllocation;
            ah->data[bucketIndex] = newAllocation;
        }

        ah->usedAllocations++;
    }

    PSYCAT_DEF_ void PsyCat_RemoveMemoryInstance_(void* memory)
    {
        if (!psyCat_allocations_.initialized)
            return;

        if (memory == NULL)
            return;

        const size_t bucketIndex = PsyCat_FindBucket_AllocationHashtable_s_
        (
            &psyCat_allocations_,
            memory
        );
        PsyCat_Allocation_* iterator = psyCat_allocations_.data[bucketIndex];
        while (iterator != NULL)
        {
            if (iterator->key == memory)
            {
                if (iterator->next == NULL && iterator->prev == NULL) // Only one element
                    psyCat_allocations_.data[bucketIndex] = NULL;
                else if (iterator->next != NULL && iterator->prev == NULL) // First element
                {
                    psyCat_allocations_.data[bucketIndex] = iterator->next;
                    psyCat_allocations_.data[bucketIndex]->prev = NULL;
                }
                else if (iterator->next == NULL && iterator->prev != NULL) // Last element
                    iterator->prev->next = NULL;
                else // Middle element
                {
                    iterator->prev->next = iterator->next;
                    iterator->next->prev = iterator->prev;
                }

                PsyCat_Delete_Allocation_(iterator);
                psyCat_allocations_.usedAllocations--;
                break;
            }

            iterator = iterator->next;
        }
    }

    PSYCAT_DEF_ void PsyCat_IgnoreLeak_(void* memory)
    {
        if (!psyCat_allocations_.initialized)
            return;

        if (memory == NULL)
            return;

        const size_t bucketIndex = PsyCat_FindBucket_AllocationHashtable_s_
        (
            &psyCat_allocations_,
            memory
        );
        PsyCat_Allocation_* iterator = psyCat_allocations_.data[bucketIndex];
        while (iterator != NULL)
        {
            if (iterator->key == memory)
            {
                iterator->value.ignored = 1;
                break;
            }

            iterator = iterator->next;
        }
    }
#endif

PSYCAT_DEF_ void* PsyCat_Malloc_(size_t bytes PSYCAT_DEBUG_INFO_ARGUMENTS_)
{
    void* memory = malloc(bytes);

#   ifdef _DEBUG
    if (memory != NULL)
        PsyCat_InsertMemoryInstance_(memory, file, 0, line);
#   endif

    return memory;
}

PSYCAT_DEF_ void PsyCat_Free(void* memory)
{
#   ifdef _DEBUG
    if (memory != NULL)
        PsyCat_RemoveMemoryInstance_(memory);
#   endif

    free(memory);
}

PSYCAT_DEF_ void* PsyCat_Realloc_(void* memory, size_t bytes PSYCAT_DEBUG_INFO_ARGUMENTS_)
{
    void* newMemory = realloc(memory, bytes);

#   ifdef _DEBUG
    if (newMemory != NULL)
    {
        PsyCat_RemoveMemoryInstance_(memory);
        memory = NULL;
        PsyCat_InsertMemoryInstance_(newMemory, file, 0, line);
    }
#   endif

    return newMemory;
}

PSYCAT_DEF_ void* PsyCat_Calloc_(size_t num, size_t size PSYCAT_DEBUG_INFO_ARGUMENTS_)
{
    void* memory = calloc(num, size);

#   ifdef _DEBUG
    if (memory != NULL)
        PsyCat_InsertMemoryInstance_(memory, file, 0, line);
#   endif

    return memory;
}

#endif

/*---------------------------------------------------------------------------------------------*//*

MIT License

Copyright (c) 2025 Hazel M. Lauster

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files(the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and /or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions :

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

*//*---------------------------------------------------------------------------------------------*/