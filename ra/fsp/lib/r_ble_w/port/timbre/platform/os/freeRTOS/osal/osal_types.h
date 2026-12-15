/*
 * Copyright (c) 2019-2021 T2 Software, Inc. All rights reserved.
 */
#ifndef __OSAL_TYPES_H__
#define __OSAL_TYPES_H__

#include <stddef.h>
#include <stdint.h>
#include "hal.h"
#include "util/print.h"

/*! \brief Defines packed message macros.
 */
#define PACKED_BEGIN
#define PACKED_END    __attribute__((packed))

/*! \brief Wrappers for print functions.  On embedded platforms, these functions
 *         can be mapped to Wsf print function to avoid the bloat of the 'C' library
 *         to support I/O.
 */

/* Check for HOSTSTACK_DISABLE_PRINTS for backwards compatibility
 * and set OSAL_PRINT_ENABLED to disable prints */
#ifdef HOSTSTACK_DISABLE_PRINTS
#undef OSAL_PRINT_ENABLED
#define OSAL_PRINT_ENABLED    0
#endif

#define STDIN                 NULL
#define OsalSprintf           SprintF
#define OsalSnprintf          SnprintF
#define OsalPuts              HalConsolePuts
#define OsalFgets             HalFgets
#if OSAL_PRINT_ENABLED == 1
#define OsalPrintf            PrintF
#else
#define OsalPrintf(...)       ((void)0)
#endif

/*! \brief Generic LTV structure */
typedef struct
{
  uint8_t length;
  uint8_t type;
  uint8_t value;
} LTV_t;

#define LTV_DATA_SIZE_EX(_x)    ((_x) + 1)

/*! \brief Nonstandard type definitions */
typedef unsigned char    uint8_t;
typedef unsigned short   uint16_t;
/*typedef unsigned int     uint32_t; */
typedef signed char      int8_t;
typedef signed short     int16_t;
/*typedef signed int       int32_t; */
typedef unsigned char    bdAddr_t[6];
typedef unsigned char    ltk_t[16];
typedef unsigned char    irk_t[16];
typedef unsigned char    csrk_t[16];
typedef unsigned char    dbHash_t[16];
typedef unsigned char    uuid128_t[16];
typedef union
{
  size_t  s;
  uint8_t u;
} osalAligned_t;

/*! \brief Defines the OSAL boolean value.
 */

typedef uint8_t bool_t;

#ifndef TRUE
#define TRUE    (1 == 1)
#endif

#ifndef FALSE
#define FALSE    (1 == 2)
#endif

#ifndef NULL
#define NULL    (void *)0
#endif

#define OsalComOpenEx(port, pPortName, baudRate, flags, callback)    OsalComOpen(port, pPortName, baudRate, callback)

#endif /* __OSAL_TYPES_H__ */
