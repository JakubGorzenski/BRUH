#ifndef SHORT_TYPES
#define SHORT_TYPES
#include <stdbool.h>

typedef unsigned char       uchar;
typedef unsigned short      ushort;
typedef unsigned int        uint;
typedef unsigned long long  ulong;
typedef signed   char       schar;
typedef signed   short      sshort;
typedef signed   int        sint;
typedef signed   long long  slong;

typedef char*   cstr;

#ifndef NULL
#define NULL (void*)0
#endif

#define KILO * (1 << 10)
#define MEGA * (1 << 20)
#define GIGA * (1 << 30)

#endif
