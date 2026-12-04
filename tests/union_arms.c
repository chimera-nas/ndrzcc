// SPDX-FileCopyrightText: 2026 Chimera-NAS Project Contributors
//
// SPDX-License-Identifier: LGPL-2.1-only

/*
 * Union arms held by value: that this file compiles at all shows the
 * generated header declares the arm structs ahead of the union.  Each arm is
 * then pushed and checked byte for byte -- the discriminant, the arm's
 * scalars, and (for the struct with a string) its deferred buffer.
 */

#include "union_arms_ndr.h"
#include <stdio.h>
#include <string.h>

static int
check(
    const char    *what,
    const uint8_t *got,
    int            got_len,
    const uint8_t *want,
    int            want_len)
{
    if (got_len != want_len || memcmp(got, want, want_len) != 0) {
        printf("FAIL: %s: %d bytes, want %d\n", what, got_len, want_len);
        return 1;
    }
    printf("PASS: %s (%d bytes)\n", what, got_len);
    return 0;
} /* check */

int
main(void)
{
    /* switch (level 1); role; name's referent id; name's max_count, offset
     * and actual_count; "AB" + NUL in UTF-16LE. */
    static const uint8_t want_basic[] = {
        0x01, 0x00, 0x00, 0x00,
        0x02, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x02, 0x00,
        0x03, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x03, 0x00, 0x00, 0x00,
        0x41, 0x00, 0x42, 0x00,
        0x00, 0x00,
    };
    /* switch (level 2); a; b. */
    static const uint8_t want_pair[] = {
        0x02, 0x00, 0x00, 0x00,
        0x07, 0x00, 0x00, 0x00,
        0x09, 0x00, 0x00, 0x00,
    };
    uint8_t              buf[256];
    struct ndr_writer    w;
    struct ua_Info       v;
    int                  rc = 0;

    memset(&v, 0, sizeof(v));
    v.switch_value = 1;
    v.u.basic.role = 2;
    v.u.basic.name = "AB";
    ndr_writer_init(&w, buf, sizeof(buf));
    ndr_push_ua_Info(&w, NDR_SCALARS, &v);
    ndr_push_ua_Info(&w, NDR_BUFFERS, &v);
    rc |= check("struct arm with a deferred string", buf, ndr_writer_length(&w),
                want_basic, (int) sizeof(want_basic));

    memset(&v, 0, sizeof(v));
    v.switch_value = 2;
    v.u.pair.a     = 7;
    v.u.pair.b     = 9;
    ndr_writer_init(&w, buf, sizeof(buf));
    ndr_push_ua_Info(&w, NDR_SCALARS, &v);
    ndr_push_ua_Info(&w, NDR_BUFFERS, &v);
    rc |= check("struct arm of scalars", buf, ndr_writer_length(&w),
                want_pair, (int) sizeof(want_pair));

    return rc;
} /* main */
