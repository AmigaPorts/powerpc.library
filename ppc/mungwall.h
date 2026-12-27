/*
    Debug aid: mungwall for AllocVecPPC/FreeVecPPC (written to chase GPMark).

    Each block gets a wall of MW_WALL bytes in front of its header and behind the
    user area, filled with MW_FILL on alloc and checked on free. The header keeps
    its layout (cookie at -16, origmem -12, pool -8, total size -4), so FreeXMsg
    and FreeXMsgPPC still recognise the block; the user size goes to -20.

        origmem                            mem              mem+size       origmem+total
        | front wall .... | size|cookie|orig|pool|total| user data ... | rear wall ... |

    A wall is checked only when its block is freed. A big rear wall also absorbs an
    overrun, so a crash that goes away with MUNGWALL on points the same way.

    Off by default: enable the MUNGWALL define below to switch it on.
*/
#ifndef PPC_MUNGWALL_H
#define PPC_MUNGWALL_H

/* #define MUNGWALL */

#ifdef MUNGWALL

#define MW_WALL         4096
#define MW_FILL         0xA5

static inline void MW_DumpWords(const char* what, ULONG* p, int n)
{
    kprintf("[PPC]   %s %08x:", what, p);
    for (int i = 0; i < n; i++)
    {
        if (i && !(i & 7)) kprintf("\n[PPC]                     ");
        kprintf(" %08x", p[i]);
    }
    kprintf("\n");
}

static inline int MW_IsRAM(ULONG p)
{
    return (p >= 0x08000000) && (p < 0x30000000) && !(p & 3);
}

/* back chain of the caller of FreeVecPPC; fr is __builtin_frame_address(0) of L_FreeVecPPC */
static inline void MW_Trace(ULONG* fr)
{
    fr = (ULONG*)fr[0];
    /* gcc-mos2wos programs: the caller of free() is in the 320-byte glue frame at +128 */
    kprintf("[PPC]   glue+128 %08x\n", fr[32]);
    for (int i = 0; i < 6 && fr; i++)
    {
        MW_DumpWords("frame", fr, 12);
        if (i == 1)
        {
            /* gcc-mos2wos free(): its frame keeps the caller's r29-r31 at +20..+28.
             * Called from SDL_MapSurface they are dst, src surface and src->map. */
            for (int r = 5; r <= 7; r++)
            {
                if (MW_IsRAM(fr[r]))
                {
                    kprintf("[PPC]   r%d of free's caller:\n", 24 + r);
                    MW_DumpWords("  mem-32", (ULONG*)(fr[r] - 32), 24);
                }
            }
        }
        fr = (ULONG*)fr[0];
    }
}

/* first and last offset (from p) of a byte that is not MW_FILL; returns the number of such bytes */
static inline ULONG MW_Scan(const UBYTE* p, ULONG len, ULONG* first, ULONG* last)
{
    ULONG bad = 0;
    for (ULONG i = 0; i < len; i++)
    {
        if (p[i] != MW_FILL)
        {
            if (!bad) *first = i;
            *last = i;
            bad++;
        }
    }
    return bad;
}

static inline void MW_Dump(const char* what, const UBYTE* p, ULONG len)
{
    if (len > 32) len = 32;
    kprintf("[PPC]   %s %08x:", what, p);
    for (ULONG i = 0; i < len; i++)
    {
        kprintf(" %02x", p[i]);
    }
    kprintf("\n");
}

#endif /* MUNGWALL */
#endif /* PPC_MUNGWALL_H */
