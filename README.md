# PsyCat
 A simple, header-only C/C++ library for logging memory leaks in a debug build.

# Using PsyCat

```#define PSYCAT_IMPLEMENTATION``` before including PsyCat.h file in *one* C or C++ file.

Example:
```
[
    #include ...
    #define PSYCAT_IMPLEMENTATION
    #include "PsyCat.h"
    ...
]
```

 Then, use PsyCat allocation functions (```PsyCat_Malloc(...)```, ```PsyCat_Free(...)```, etc.) in place of std library memory functions, and call ```PsyCat_DumpMemoryLeaks(...)``` to get a log of the current state of all unfreed allocations. 
 
 If memory is meant to be freed by something other than the program, the memory can be flagged as ignored using ```PsyCat_IgnoreLeak(...)```.

# Customizing PsyCat using the preprocessor

To customize PsyCat.h, a programmer may ```#define``` one of the following macros before including
the file:
 - ```PSYCAT_PANIC(psyCat_Errno)```: When encountering an error, this macro will be envoked. The argument ```psyCat_Errno``` is the errno resulting from the error.
   - default: ```exit(psyCat_Errno);```
 - ```PSYCAT_DUMP_IGNORED```: ```PsyCat_DumpMemoryLeaks(psyCat_OutputStream)``` will print out ignored allocations, with an added marker indicating they were ignored.
   - default: not defined
 - ```PSYCAT_STATIC```: All functions will be made ```static```.
   - default: not defined
