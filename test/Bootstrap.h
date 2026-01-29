// See bottom of file for license info

#ifndef BOOTS_H
#define BOOTS_H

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
        [#define BOOTS_IMPLEMENTATION] before including this file in *one* C or C++ file.
        Example:
        [
            #include ...
            #define BOOTS_IMPLEMENTATION
            #include "Boots.h"
            ...
        ]

    CUSTOMIZATION:
        To customize the library, it is suggested that Boots.h is wrapped with the custom 
        parameters in a seperate header file.
        Example:
        [
            #ifndef MY_BOOTS_WRAPPER
            #define MY_BOOTS_WRAPPER
            #include "MyErrorSystem.h"
            #define BOOTS_PANIC(boots_Errno) MyHandleErrno(boots_Errno);
            #include "Boots.h"
            #endif
        ]

        To customize Boots.h, a programmer may [#define] one of the following macros before
        including the file:
        - [BOOTS_PANIC(boots_Errno)]: When encountering an error, this macro will be envoked.
        The argument [boots_Errno] is the errno resulting from the error.
            - default: [exit(boots_Errno);]
        - [BOOTS_DUMP_IGNORED]: [Boots_DumpMemoryLeaks(boots_OutputStream)] will print out
        ignored allocations, with an added marker indicating they were ignored.
            - default: not defined
        - [BOOTS_STATIC]: All functions will be made [static].
            - default: not defined

    VERSION HISTORY:
        v1.0.2 (29/1/26): Added section to README.md discussing MakeBootstrap.py and testing
            Boots, as well as miscellanious punctuation, a CMake version number, and rebuilding 
            Bootstrap.h.
        v1.0.1 (28/1/26): Added missing README.md, fix gramatical errors.
        v1.0.0 (28/12/25): First release, first test cases written.

*//*---------------------------------------------------------------------------------------------*/


// TODO: This banner is not idiot (me) proof
/*!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!*/
/*!!!!!! IF CHANGING FUNCTION ANNOTATIONS, ALSO CHANGE THE CORRESPONDING MACRO ANNOTATIONS !!!!!!*/
/*!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!*/

// Macro customization

#ifndef BOOTS_VERSION_CSTRING
    // Last update: (28/1/26)
#   define BOOTS_VERSION_MAJOR 1
    // Last update: (28/1/26)
#   define BOOTS_VERSION_MINOR 0
    // Last update: (28/1/26)
#   define BOOTS_VERSION_REVISION 2

#   define BOOTS_STRINGIFY_(str) #str
#   define BOOTS_STRINGIFY_MACRO_(token) BOOTS_STRINGIFY_(token)

    // Last update: (28/1/26)
#   define BOOTS_VERSION_CSTRING "v" BOOTS_STRINGIFY_MACRO_(BOOTS_VERSION_MAJOR) "." BOOTS_STRINGIFY_MACRO_(BOOTS_VERSION_MINOR)  "." BOOTS_STRINGIFY_MACRO_(BOOTS_VERSION_REVISION) 
#endif

#ifndef BOOTS_DEF_
#   ifdef BOOTS_STATIC
#       define BOOTS_DEF_ static
#   else
#       define BOOTS_DEF_ extern
#   endif
#endif

#ifdef _MSC_VER
#   define BOOTS_FORCE_INLINE_ __forceinline
#else
#   define BOOTS_FORCE_INLINE_ inline __attribute__((always_inline))
#endif

#ifndef BOOTS_PANIC
    // Passes the [errno] of the failed error, or [ENOMEM] if there is no available memory
#   define BOOTS_PANIC(boots_Errno) exit(boots_Errno);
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
    // [BOOTS_DEBUG_INFO_ARGUMENTS_] is used to declare the internal functions dependent on 
    // [_DEBUG]
#   define BOOTS_DEBUG_INFO_ARGUMENTS_ , const char* file, int line
    // [BOOTS_DEBUG_INFO_VALUES_] is used for the macros which are used to call the internal
    // functions, also dependent on [_DEBUG]
#   define BOOTS_DEBUG_INFO_VALUES_ , __FILE__, __LINE__

    // Dump logs of all instances of [Boots_Malloc(size_t)] and [Boots_Calloc(size_t)] being
    // called without the memory being freed by [Boots_Free(void*)]
    // Types:
    // - [boots_OutputStream]: FILE* const
    // Return type: void
#   define Boots_DumpMemoryLeaks(boots_OutputStream) Boots_DumpMemoryLeaks_  \
    (                                                                           \
        (boots_OutputStream)                                                   \
    )

    // Internal function, use [Boots_DumpMemoryLeaks(stream)] macro instead.
    BOOTS_DEF_ void Boots_DumpMemoryLeaks_(FILE* const outputStream);

    // Mark a memory as not having "leaked," useful for cases where the OS will clean up your
    // mess for you. You dirty little programmer, you!
    // Types:
    // - [boots_Memory]: void*
    // Return type: void
#   define Boots_IgnoreLeak(boots_Memory) Boots_IgnoreLeak_((boots_Memory))

    // Internal function, use [Boots_IgnoreLeak_(memory)] macro instead.
    BOOTS_DEF_ void Boots_IgnoreLeak_(void* memory);
#else
#   define BOOTS_DEBUG_INFO_ARGUMENTS_
#   define BOOTS_DEBUG_INFO_VALUES_

    // Nothing when not in [_DEBUG]
#   define Boots_DumpMemoryLeaks(boots_OutputStream)

    // Nothing when not in [_DEBUG]
#   define Boots_IgnoreLeak(boots_Memory)
#endif

// Allocate [boots_Bytes] amount of memory
// NOTE: ANYTHING ALLOCATED WITH [Boots_Malloc] MUST BE REALLOCATED WITH [Boots_Realloc] AND
// FREED WITH [Boots_Free], OR THE MEMORY LEAK CHECKING BREAKS.
// Types:
// - [boots_Bytes]: size_t
// Return type: void*
#define Boots_Malloc(boots_Bytes) Boots_Malloc_((boots_Bytes) BOOTS_DEBUG_INFO_VALUES_)

// Internal function, use [Boots_Malloc(bytes)] macro instead.
BOOTS_DEF_ void* Boots_Malloc_(size_t bytes BOOTS_DEBUG_INFO_ARGUMENTS_);

// Boots_Free [memory] from the heap and set [memory] to be a NULL pointer
BOOTS_DEF_ void Boots_Free(void* memory);

// Reallocate [boots_Memory] to be a size of [boots_Bytes]
// Types:
// - [boots_Memory]: void*
// - [boots_Bytes]: size_t
// Return type: void
#define Boots_Realloc(boots_Memory, boots_Bytes) Boots_Realloc_ \
(                                                                   \
    (boots_Memory),                                                \
    (boots_Bytes)                                                  \
    BOOTS_DEBUG_INFO_VALUES_                                       \
)

// Internal function, use [Boots_Reallocate(memory, bytes)] macro instead.
BOOTS_DEF_ void* Boots_Realloc_(void* memory, size_t bytes BOOTS_DEBUG_INFO_ARGUMENTS_);

// Contiguously allocate [boots_Num] blocks of size [boots_Size], set all memory to be 0
// NOTE: ANYTHING ALLOCATED WITH [Boots_Malloc] MUST BE REALLOCATED WITH [Boots_Realloc] AND
// FREED WITH [Boots_Free], OR THE MEMORY LEAK CHECKING BREAKS.
// Types:
// - [boots_Num]: size_t
// - [boots_Size]: size_t
// Return type: void*
#define Boots_Calloc(boots_Num, boots_Size) Boots_Calloc_   \
(                                                               \
    (boots_Num),                                               \
    (boots_Size)                                               \
    BOOTS_DEBUG_INFO_VALUES_                                   \
)

/// Internal function, use [Boots_Calloc(bytes)] macro instead.
BOOTS_DEF_ void* Boots_Calloc_(size_t num, size_t size BOOTS_DEBUG_INFO_ARGUMENTS_);

#ifdef __cplusplus
}
#endif

#endif

// Implementation

#ifdef BOOTS_IMPLEMENTATION
#include <errno.h>
#include <stdlib.h>
#include <string.h>

#ifdef _DEBUG
    typedef struct Boots_MemoryInstance_s_
    {
        char* file;
        int ignored;
        int line;
    } Boots_MemoryInstance_;

    BOOTS_DEF_ Boots_MemoryInstance_ Boots_Construct_MemoryInstance_
    (
        const char* file, 
        int ignored,
        int line
    )
    {
        Boots_MemoryInstance_ mi = { 0 };

        const size_t fileLength = strnlen_s(file, _MAX_PATH);
        const size_t fileSizeBytes = sizeof *mi.file * (fileLength + 1);
        mi.file = malloc(fileSizeBytes);
        if (mi.file == NULL)
            BOOTS_PANIC(ENOMEM)

        mi.file[fileLength] = '\0';

        errno_t e = strncpy_s(mi.file, fileSizeBytes, file, fileLength);
        if (e != 0)
            BOOTS_PANIC(e);

        mi.ignored = ignored;
        mi.line = line;

        return mi;
    }

    BOOTS_DEF_ void Boots_Destruct_MemoryInstance_(Boots_MemoryInstance_* mi)
    {
        free(mi->file);
        mi->file = NULL;
    }

    typedef struct Boots_Allocation_s_
    {
        void* key;
        Boots_MemoryInstance_ value;
        struct Boots_Allocation_s_* next, * prev;
    } Boots_Allocation_;

    BOOTS_DEF_ Boots_Allocation_* Boots_New_Allocation_(void* key, Boots_MemoryInstance_ value)
    {
        Boots_Allocation_* result = malloc(sizeof *result);
        if (result == NULL)
            BOOTS_PANIC(ENOMEM)

        result->key = key;
        result->value = value;
        result->next = NULL;
        result->prev = NULL;
        return result;
    }

    BOOTS_DEF_ void Boots_Delete_Allocation_(Boots_Allocation_* a)
    {
        a->key = NULL;
        Boots_Destruct_MemoryInstance_(&a->value);
        a->next = NULL;
        a->prev = NULL;
        free(a);
        a = NULL;
    }

    BOOTS_DEF_ void Boots_FreeAllocationList_(Boots_Allocation_* node)
    {
        // Backtrack to start (sanity)
        Boots_Allocation_* iterator = node;
        while (node->prev != NULL)
            node = node->prev;

        while (iterator != NULL)
        {
            Boots_Allocation_* prev = iterator;
            iterator = iterator->next;
            Boots_Delete_Allocation_(prev);
        }
    }

    // Implementation by Austin Appleby (https://github.com/aappleby/smhasher)
    BOOTS_DEF_ BOOTS_FORCE_INLINE_ uint64_t Boots_MurmerHash3Mix_(uint64_t k)
    {
        k ^= k >> 33;
        k *= 0xff51afd7ed558ccdllu;
        k ^= k >> 33;
        k *= 0xc4ceb9fe1a85ec53llu;
        k ^= k >> 33;

        return k;
    }

    struct Boots_AllocationHashtable_s_
    {
        int initialized;
        Boots_Allocation_** data;
        size_t usedAllocations, size;
    } boots_allocations_ = { 0 };

#   define BOOTS_ALLOCATION_HASHTABLE_DEFAULT_SIZE_ 16

    BOOTS_DEF_ void Boots_DumpMemoryLeaks_(FILE* const outputStream)
    {
        for (size_t i = 0; i < boots_allocations_.size; i++)
        {
            Boots_Allocation_* iterator = boots_allocations_.data[i];
            
            while (iterator != NULL)
            {
#               ifndef BOOTS_DUMP_IGNORED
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
                    BOOTS_PANIC(e)
                }

                iterator = iterator->next;
            }
        }
    }

    BOOTS_DEF_ void Boots_InsertInto_AllocationHashtable_s_
    (
        struct Boots_AllocationHashtable_s_* ah,
        void* memory,
        const char* file,
        int ignored,
        int line
    );

    static_assert
    (
        sizeof(void*) == sizeof(uint64_t), 
        "Boots expects [void*] to be the same size as [uint64_t]. Please redefine."
    );
    BOOTS_DEF_ BOOTS_FORCE_INLINE_ uint64_t Boots_FindBucket_AllocationHashtable_s_
    (
        struct Boots_AllocationHashtable_s_* ah, 
        void* ptr
    )
    {
        return Boots_MurmerHash3Mix_((uint64_t)ptr) % ah->size;
    }

    BOOTS_DEF_ void Boots_Grow_AllocationHashtable_s_(struct Boots_AllocationHashtable_s_* ah)
    {
        const size_t newSize = (BOOTS_ALLOCATION_HASHTABLE_DEFAULT_SIZE_ > ah->size * 2)
            ? BOOTS_ALLOCATION_HASHTABLE_DEFAULT_SIZE_
            : ah->size * 2;

        struct Boots_AllocationHashtable_s_ newAH = { 0 };

        const size_t newSizeBytes = sizeof * newAH.data * newSize;
        newAH.data = malloc(newSizeBytes);
        if (newAH.data == NULL)
            BOOTS_PANIC(ENOMEM)

        if (memset(newAH.data, 0, newSizeBytes) == NULL)
            BOOTS_PANIC(EINVAL)

        newAH.usedAllocations = 0;
        newAH.size = newSize;
        newAH.initialized = 1;

        for (size_t i = 0; i < ah->size; i++)
        {
            Boots_Allocation_* iterator = ah->data[i];

            if (iterator == NULL)
                continue;

            while (iterator != NULL)
            {
                Boots_InsertInto_AllocationHashtable_s_
                (
                    &newAH,
                    iterator->key,
                    iterator->value.file,
                    iterator->value.ignored,
                    iterator->value.line
                );
                iterator = iterator->next;
            }

            Boots_FreeAllocationList_(ah->data[i]);
        }

        free(ah->data);
        ah->data = NULL;

        *ah = newAH;
    }

    BOOTS_DEF_ void Boots_InitializeAllocations_(void)
    {
        const size_t dataSizeBytes = sizeof *boots_allocations_.data
            * BOOTS_ALLOCATION_HASHTABLE_DEFAULT_SIZE_;
        boots_allocations_.data = malloc(dataSizeBytes);
        if (boots_allocations_.data == NULL)
            BOOTS_PANIC(ENOMEM)

        if (memset(boots_allocations_.data, 0, dataSizeBytes) == NULL)
            BOOTS_PANIC(EINVAL)

        boots_allocations_.usedAllocations = 0;
        boots_allocations_.size = BOOTS_ALLOCATION_HASHTABLE_DEFAULT_SIZE_;
        boots_allocations_.initialized = 1;
    }

    BOOTS_DEF_ void Boots_InsertMemoryInstance_
    (
        void* memory,
        const char* file, 
        int ignored, 
        int line
    )
    {
        if (!boots_allocations_.initialized)
            Boots_InitializeAllocations_();

        Boots_InsertInto_AllocationHashtable_s_(&boots_allocations_, memory, file, ignored, line);
    }

    BOOTS_DEF_ void Boots_InsertInto_AllocationHashtable_s_
    (
        struct Boots_AllocationHashtable_s_* ah,
        void* memory,
        const char* file,
        int ignored,
        int line
    )
    {
        if ((double)ah->usedAllocations / (double)ah->size >= 0.5)
            Boots_Grow_AllocationHashtable_s_(ah);

        Boots_Allocation_* newAllocation = Boots_New_Allocation_
        (
            memory,
            Boots_Construct_MemoryInstance_(file, ignored, line)
        );

        const size_t bucketIndex = Boots_FindBucket_AllocationHashtable_s_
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

    BOOTS_DEF_ void Boots_RemoveMemoryInstance_(void* memory)
    {
        if (!boots_allocations_.initialized)
            return;

        if (memory == NULL)
            return;

        const size_t bucketIndex = Boots_FindBucket_AllocationHashtable_s_
        (
            &boots_allocations_,
            memory
        );
        Boots_Allocation_* iterator = boots_allocations_.data[bucketIndex];
        while (iterator != NULL)
        {
            if (iterator->key == memory)
            {
                if (iterator->next == NULL && iterator->prev == NULL) // Only one element
                    boots_allocations_.data[bucketIndex] = NULL;
                else if (iterator->next != NULL && iterator->prev == NULL) // First element
                {
                    boots_allocations_.data[bucketIndex] = iterator->next;
                    boots_allocations_.data[bucketIndex]->prev = NULL;
                }
                else if (iterator->next == NULL && iterator->prev != NULL) // Last element
                    iterator->prev->next = NULL;
                else // Middle element
                {
                    iterator->prev->next = iterator->next;
                    iterator->next->prev = iterator->prev;
                }

                Boots_Delete_Allocation_(iterator);
                boots_allocations_.usedAllocations--;
                break;
            }

            iterator = iterator->next;
        }
    }

    BOOTS_DEF_ void Boots_IgnoreLeak_(void* memory)
    {
        if (!boots_allocations_.initialized)
            return;

        if (memory == NULL)
            return;

        const size_t bucketIndex = Boots_FindBucket_AllocationHashtable_s_
        (
            &boots_allocations_,
            memory
        );
        Boots_Allocation_* iterator = boots_allocations_.data[bucketIndex];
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

BOOTS_DEF_ void* Boots_Malloc_(size_t bytes BOOTS_DEBUG_INFO_ARGUMENTS_)
{
    void* memory = malloc(bytes);

#   ifdef _DEBUG
    if (memory != NULL)
        Boots_InsertMemoryInstance_(memory, file, 0, line);
#   endif

    return memory;
}

BOOTS_DEF_ void Boots_Free(void* memory)
{
#   ifdef _DEBUG
    if (memory != NULL)
        Boots_RemoveMemoryInstance_(memory);
#   endif

    free(memory);
}

BOOTS_DEF_ void* Boots_Realloc_(void* memory, size_t bytes BOOTS_DEBUG_INFO_ARGUMENTS_)
{
    void* newMemory = realloc(memory, bytes);

#   ifdef _DEBUG
    if (newMemory != NULL)
    {
        Boots_RemoveMemoryInstance_(memory);
        memory = NULL;
        Boots_InsertMemoryInstance_(newMemory, file, 0, line);
    }
#   endif

    return newMemory;
}

BOOTS_DEF_ void* Boots_Calloc_(size_t num, size_t size BOOTS_DEBUG_INFO_ARGUMENTS_)
{
    void* memory = calloc(num, size);

#   ifdef _DEBUG
    if (memory != NULL)
        Boots_InsertMemoryInstance_(memory, file, 0, line);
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