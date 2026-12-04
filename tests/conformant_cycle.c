// SPDX-FileCopyrightText: 2026 Chimera-NAS Project Contributors
//
// SPDX-License-Identifier: LGPL-2.1-only

/*
 * A conformant array of a type that embeds the array's own struct by value:
 * that this file compiles at all shows the generated header declares the
 * struct holding the array first.  A one-level tree is then pushed and
 * checked byte for byte -- the outer n and the array's referent id, then
 * the deferred array: max_count and the one element's scalars (its tag, and
 * the nested tree's zero count and NULL array pointer).  The bytes pin how
 * ndrzcc marshals an unstarred conformant array, as an embedded pointer.
 */

#include "conformant_cycle_ndr.h"
#include <stdio.h>
#include <string.h>

int
main(void)
{
    /* n; kids' referent id; kids' max_count; kids[0].tag; kids[0].sub.n;
     * kids[0].sub.kids (NULL). */
    static const uint8_t want[] = {
        0x01, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x02, 0x00,
        0x01, 0x00, 0x00, 0x00,
        0x05, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
    };
    uint8_t              buf[256];
    struct ndr_writer    w;
    struct cc_Tree       tree;
    struct cc_Node       kid;
    int                  len;

    memset(&kid, 0, sizeof(kid));
    kid.tag = 5;
    memset(&tree, 0, sizeof(tree));
    tree.n    = 1;
    tree.kids = &kid;

    ndr_writer_init(&w, buf, sizeof(buf));
    ndr_push_cc_Tree(&w, NDR_SCALARS, &tree);
    ndr_push_cc_Tree(&w, NDR_BUFFERS, &tree);
    len = ndr_writer_length(&w);

    if (len != (int) sizeof(want) || memcmp(buf, want, sizeof(want)) != 0) {
        printf("FAIL: tree with one child: %d bytes, want %d\n",
               len, (int) sizeof(want));
        return 1;
    }
    printf("PASS: tree with one child (%d bytes)\n", len);
    return 0;
} /* main */
