/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*
 * rm_lwip_w_inet_checksum.c
 *
 *  Created on: 14-Oct-2024
 *      Author: renesas
 */

#include <string.h>
#include <stdint.h>
#include "lwip/opt.h"

#include "lwip/inet_chksum.h"
#include "lwip/def.h"

static inline u16_t
rm_lwip_fold64(uint64_t acc, int swapped)
{
    uint32_t sum = (uint32_t)(acc >> 32) + (uint32_t)acc;
    if (sum < (uint32_t)acc)
    {
        sum++;
    }
    sum = (sum >> 16) + (sum & 0x0000ffffUL);
    sum = (sum >> 16) + (sum & 0x0000ffffUL);
    if (swapped)
    {
        sum = ((sum & 0x00ffUL) << 8) | ((sum & 0xff00UL) >> 8);
    }
    return (u16_t)sum;
}

/*
 * Word kernels. All return a 32-bit one's-complement partial sum (end-around
 * carry already added) of the n bytes processed; n must be a multiple of 4.
 *
 *   rm_lwip_cks_words(src, n)               src 4-byte aligned
 *   rm_lwip_cks_copy_words_a(dst, src, n)   dst and src 4-byte aligned
 *   rm_lwip_cks_copy_words_u(dst, src, n)   dst 4-byte aligned, src any
 *
 * On Thumb-2 (Cortex-M33) they are hand-written: LDM/STM of 8 words and an
 * ADCS carry chain, i.e. one ALU cycle per word. TEQ is used for the loop
 * test because it leaves the carry flag intact. The unaligned-source variant
 * uses single LDRs, which M33 permits unaligned (CCR.UNALIGN_TRP is clear);
 * LDM/LDRD would fault.
 */
#if defined(__GNUC__) && defined(__thumb2__)

__attribute__((naked, noinline)) static uint32_t
rm_lwip_cks_words(const void *src, uint32_t n)
{
    __asm volatile (
        "push   {r4-r11}            \n"
        "movs   r2, #0              \n"
        "and    r12, r1, #28        \n"
        "bic    r1, r1, #31         \n"
        "add    r1, r0, r1          \n"
        "teq    r0, r1              \n"
        "beq    2f                  \n"
        "adds   r2, r2, #0          \n" /* C = 0 */
        "1:                         \n"
        "ldmia  r0!, {r4-r11}       \n"
        "adcs   r2, r2, r4          \n"
        "adcs   r2, r2, r5          \n"
        "adcs   r2, r2, r6          \n"
        "adcs   r2, r2, r7          \n"
        "adcs   r2, r2, r8          \n"
        "adcs   r2, r2, r9          \n"
        "adcs   r2, r2, r10         \n"
        "adcs   r2, r2, r11         \n"
        "teq    r0, r1              \n"
        "bne    1b                  \n"
        "adc    r2, r2, #0          \n"
        "2:                         \n"
        "cmp    r12, #0             \n"
        "beq    4f                  \n"
        "3:                         \n"
        "ldr    r4, [r0], #4        \n"
        "adds   r2, r2, r4          \n"
        "adc    r2, r2, #0          \n"
        "subs   r12, r12, #4        \n"
        "bne    3b                  \n"
        "4:                         \n"
        "mov    r0, r2              \n"
        "pop    {r4-r11}            \n"
        "bx     lr                  \n"
        );
}

__attribute__((naked, noinline)) static uint32_t
rm_lwip_cks_copy_words_a(void *dst, const void *src, uint32_t n)
{
    __asm volatile (
        "push   {r4-r11}            \n"
        "movs   r3, #0              \n"
        "and    r12, r2, #28        \n"
        "bic    r2, r2, #31         \n"
        "add    r2, r1, r2          \n"
        "teq    r1, r2              \n"
        "beq    2f                  \n"
        "adds   r3, r3, #0          \n" /* C = 0 */
        "1:                         \n"
        "ldmia  r1!, {r4-r11}       \n"
        "stmia  r0!, {r4-r11}       \n"
        "adcs   r3, r3, r4          \n"
        "adcs   r3, r3, r5          \n"
        "adcs   r3, r3, r6          \n"
        "adcs   r3, r3, r7          \n"
        "adcs   r3, r3, r8          \n"
        "adcs   r3, r3, r9          \n"
        "adcs   r3, r3, r10         \n"
        "adcs   r3, r3, r11         \n"
        "teq    r1, r2              \n"
        "bne    1b                  \n"
        "adc    r3, r3, #0          \n"
        "2:                         \n"
        "cmp    r12, #0             \n"
        "beq    4f                  \n"
        "3:                         \n"
        "ldr    r4, [r1], #4        \n"
        "str    r4, [r0], #4        \n"
        "adds   r3, r3, r4          \n"
        "adc    r3, r3, #0          \n"
        "subs   r12, r12, #4        \n"
        "bne    3b                  \n"
        "4:                         \n"
        "mov    r0, r3              \n"
        "pop    {r4-r11}            \n"
        "bx     lr                  \n"
        );
}

__attribute__((naked, noinline)) static uint32_t
rm_lwip_cks_copy_words_u(void *dst, const void *src, uint32_t n)
{
    __asm volatile (
        "push   {r4-r11}            \n"
        "movs   r3, #0              \n"
        "and    r12, r2, #28        \n"
        "bic    r2, r2, #31         \n"
        "add    r2, r1, r2          \n"
        "teq    r1, r2              \n"
        "beq    2f                  \n"
        "adds   r3, r3, #0          \n" /* C = 0 */
        "1:                         \n"
        "ldr    r4, [r1, #0]        \n"
        "ldr    r5, [r1, #4]        \n"
        "ldr    r6, [r1, #8]        \n"
        "ldr    r7, [r1, #12]       \n"
        "ldr    r8, [r1, #16]       \n"
        "ldr    r9, [r1, #20]       \n"
        "ldr    r10, [r1, #24]      \n"
        "ldr    r11, [r1, #28]      \n"
        "add    r1, r1, #32         \n" /* ADD (no S): carry chain intact */
        "stmia  r0!, {r4-r11}       \n"
        "adcs   r3, r3, r4          \n"
        "adcs   r3, r3, r5          \n"
        "adcs   r3, r3, r6          \n"
        "adcs   r3, r3, r7          \n"
        "adcs   r3, r3, r8          \n"
        "adcs   r3, r3, r9          \n"
        "adcs   r3, r3, r10         \n"
        "adcs   r3, r3, r11         \n"
        "teq    r1, r2              \n"
        "bne    1b                  \n"
        "adc    r3, r3, #0          \n"
        "2:                         \n"
        "cmp    r12, #0             \n"
        "beq    4f                  \n"
        "3:                         \n"
        "ldr    r4, [r1], #4        \n"
        "str    r4, [r0], #4        \n"
        "adds   r3, r3, r4          \n"
        "adc    r3, r3, #0          \n"
        "subs   r12, r12, #4        \n"
        "bne    3b                  \n"
        "4:                         \n"
        "mov    r0, r3              \n"
        "pop    {r4-r11}            \n"
        "bx     lr                  \n"
        );
}

#else /* portable C fallback */

static uint32_t
rm_lwip_cks_words(const void *src, uint32_t n)
{
    const uint32_t *pl = (const uint32_t *)src;
    uint64_t acc = 0;

    for (; n >= 32; n -= 32, pl += 8)
    {
        acc += (uint64_t)pl[0] + pl[1] + pl[2] + pl[3] + pl[4] + pl[5] + pl[6] + pl[7];
    }
    for (; n >= 4; n -= 4)
    {
        acc += *pl++;
    }
    acc = (acc >> 32) + (acc & 0xffffffffULL);
    return (uint32_t)((acc >> 32) + acc);
}

static uint32_t
rm_lwip_cks_copy_words_u(void *dst, const void *src, uint32_t n)
{
    uint32_t *dl = (uint32_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    uint64_t acc = 0;

    for (; n >= 4; n -= 4, s += 4)
    {
        uint32_t w;
        memcpy(&w, s, sizeof(w));
        *dl++ = w;
        acc += w;
    }
    acc = (acc >> 32) + (acc & 0xffffffffULL);
    return (uint32_t)((acc >> 32) + acc);
}

#define rm_lwip_cks_copy_words_a rm_lwip_cks_copy_words_u

#endif

u16_t
rm_lwip_chksum(const void *dataptr, int len)
{
    const uint8_t *pb = (const uint8_t *)dataptr;
    uint64_t acc = 0;
    int odd = (uintptr_t)pb & 1;

    if (odd && len > 0)
    {
        ((uint8_t *)&acc)[1] = *pb++;
        len--;
    }

    if (((uintptr_t)pb & 2) && len >= 2)
    {
        acc += *(const uint16_t *)pb;
        pb += 2;
        len -= 2;
    }

    if (len >= 4)
    {
        uint32_t n = (uint32_t)len & ~3UL;
        acc += rm_lwip_cks_words(pb, n);
        pb += n;
        len -= (int)n;
    }

    if (len >= 2)
    {
        acc += *(const uint16_t *)pb;
        pb += 2;
        len -= 2;
    }

    if (len > 0)
    {
        /* Add the trailing byte as a full-width value so its carry is not lost */
        uint16_t t = 0;
        ((uint8_t *)&t)[0] = *pb;
        acc += t;
    }

    return rm_lwip_fold64(acc, odd);
}

u16_t
rm_lwip_chksum_copy(void *dst, const void *src, u16_t len)
{
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    uint64_t acc = 0;
    int l = (int)len;
    int odd = (uintptr_t)d & 1;

    if (odd && l > 0)
    {
        uint8_t b = *s++;
        *d++ = b;
        ((uint8_t *)&acc)[1] = b;
        l--;
    }

    if (((uintptr_t)d & 2) && l >= 2)
    {
        uint16_t w;
        memcpy(&w, s, sizeof(w));
        *(uint16_t *)d = w;
        acc += w;
        s += 2;
        d += 2;
        l -= 2;
    }

    /* dst is now 4-byte aligned; src may not be */
    if (l >= 4)
    {
        uint32_t n = (uint32_t)l & ~3UL;
        if (((uintptr_t)s & 3) == 0)
        {
            acc += rm_lwip_cks_copy_words_a(d, s, n);
        }
        else
        {
            acc += rm_lwip_cks_copy_words_u(d, s, n);
        }
        s += n;
        d += n;
        l -= (int)n;
    }

    if (l >= 2)
    {
        uint16_t w;
        memcpy(&w, s, sizeof(w));
        *(uint16_t *)d = w;
        acc += w;
        s += 2;
        d += 2;
        l -= 2;
    }

    if (l > 0)
    {
        /* Add the trailing byte as a full-width value so its carry is not lost */
        uint16_t t = 0;
        uint8_t b = *s;
        *d = b;
        ((uint8_t *)&t)[0] = b;
        acc += t;
    }

    return rm_lwip_fold64(acc, odd);
}

#if (LWIP_CHKSUM_ALGORITHM == 4) /* Alternative version #4 by Dialog */
u16_t
lwip_standard_chksum(const void *dataptr, int len)
{
	u32_t acc;
	u16_t src;
	int 	curlen;
	const u8_t *octetptr , *end_ptr;
	u32_t *long_ptr , *temp_ptr;
	unsigned long src_bin;

    	acc = 0;
	long_ptr = (u32_t *)(const void *)dataptr;

	end_ptr = dataptr + len;
	temp_ptr = long_ptr;
	/* 4 byte alignment checking */
	src_bin = dataptr;
	if (!(src_bin & ~3))
	{
		while(long_ptr < end_ptr)
		{
			temp_ptr = long_ptr;
			acc += (*long_ptr & LOWER_16_MASK);
			acc += (*long_ptr >> SHIFT_BY_16);
			long_ptr++;
		}
		long_ptr = temp_ptr;
	}

	/* after 4 byte checksum , remaining checking */
	octetptr = (char *)long_ptr;
	curlen = end_ptr - octetptr;

	while(curlen > 1)
	{
		src = (*octetptr) << 8;
		octetptr++;

		/* declare second octet as least significant */
		src |= (*octetptr);
		octetptr++;
		acc += src;
		curlen -= 2;
	}

	if (curlen > 0)
	{
  		/* accumulate remaining octet */
		src = (*octetptr) << 8;
		acc += src;
	}

	/* add deferred carry bits */
	acc = (acc >> 16) + (acc & 0x0000ffffUL);
	acc = (acc >> 16) + (acc & 0x0000ffffUL);

	return lwip_htons((u16_t)acc);
}
#endif


