// Copyright (c) 2019-2021, 2024, 2026 Dennis van der Boon
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#pragma pack(push,2)
#include <exec/types.h>
#include <exec/nodes.h>
#include <exec/lists.h>
#include <powerpc/powerpc.h>
#include <powerpc/memoryPPC.h>
#pragma pack(pop)

#include "../libfunc.h"
#include "../support.h"
#include "../../src/powerpc.h"
#include "../../src/constants.h"
#include "../mungwall.h"

LONG L_FreeVecPPC(struct PrivatePPCBase* PowerPCBase, APTR memblock)
{
    DFUNC(kprintf("[PPC] powerpc.library/FreeVecPPC(%08x)\n", memblock));
    
    if (memblock)
    {
        ULONG* myMemblock = memblock;
        if (myMemblock[-4] != MAGIC_COOKIE)
        {
#ifdef MUNGWALL
            kprintf("[PPC] FreeVecPPC: bad block %08x (cookie %08x)\n", memblock, myMemblock[-4]);
            MW_Trace(__builtin_frame_address(0));
#endif
            HaltError(ERR_ECOR);
        }
        else
        {
#ifdef MUNGWALL
            ULONG origmem = myMemblock[-3];
            ULONG total   = myMemblock[-1];
            ULONG size    = myMemblock[-5];
            UBYTE* front  = (UBYTE*)origmem;
            ULONG  flen   = (ULONG)&myMemblock[-5] - origmem;
            UBYTE* rear   = (UBYTE*)memblock + size;
            ULONG  rlen   = origmem + total - (ULONG)rear;
            ULONG  ff = 0, fl = 0, rf = 0, rl = 0, fbad = 0, rbad = 0;

            if ((ULONG)memblock + size > origmem + total)
            {
                kprintf("[PPC] MUNGWALL: block %08x size word %08x is damaged (total %08x)\n", memblock, size, total);
                MW_Trace(__builtin_frame_address(0));
            }
            else
            {
                fbad = MW_Scan(front, flen, &ff, &fl);
                rbad = MW_Scan(rear, rlen, &rf, &rl);
            }
            if (fbad)
            {
                /* offsets counted back from the user size word */
                kprintf("[PPC] MUNGWALL: block %08x size %08x: front wall hit, %d bytes, %d..%d bytes before the header\n",
                        memblock, size, fbad, flen - fl, flen - ff);
                MW_Dump("front", front + ff, fl - ff + 1);
            }
            if (rbad)
            {
                kprintf("[PPC] MUNGWALL: block %08x size %08x: rear wall hit, %d bytes, end+%d..end+%d\n",
                        memblock, size, rbad, rf, rl);
                MW_Dump("rear", rear + rf, rl - rf + 1);
            }
            if (fbad || rbad)
            {
                MW_Trace(__builtin_frame_address(0));
            }
#endif
            L_FreePooledPPC(PowerPCBase, (APTR)myMemblock[-2], (APTR)myMemblock[-3], myMemblock[-1]);
        }
    }

    return MEMERR_SUCCESS;
}
