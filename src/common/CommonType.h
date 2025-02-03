/*****************************************************************
*****************************************************************/

#ifndef    __COMMONTYPE_H
#define    __COMMONTYPE_H

//==================================================================================================
//  Basic data type definition
//==================================================================================================
#ifndef CHAR
typedef char            CHAR;
#endif

#ifndef S8
typedef signed char     S8;
#endif

#ifndef U8
typedef unsigned char   U8;
#endif

#ifndef S16
typedef signed short    S16;
#endif

#ifndef U16
typedef unsigned short  U16;
#endif

#ifndef S32
typedef signed long      S32;
#endif

#ifndef U32
typedef unsigned long    U32;
#endif

#ifndef F32
typedef float           F32;
#endif

#ifndef F64
typedef double          F64;
#endif

#ifndef BOOL
typedef S32             BOOL;
#endif

#ifndef  TRUE
#define    TRUE    1
#endif

#ifndef  FALSE
#define    FALSE   0
#endif

// Action函数指针
typedef void (*FPAction)(void);

// Work函数指针
typedef void (*FPWork)(void *p);

#ifndef NULL
#ifdef __cplusplus
#define NULL    0
#else
#define NULL    ((void *)0)
#endif
#endif

#endif  // COMMON TYPE
