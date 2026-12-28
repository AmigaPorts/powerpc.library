/*
    Copyright © 2026 Michal Schulz <michal.schulz@gmx.de>
    https://github.com/michalsc

    This Source Code Form is subject to the terms of the
    Mozilla Public License, v. 2.0. If a copy of the MPL was not distributed
    with this file, You can obtain one at http://mozilla.org/MPL/2.0/.
*/

#pragma pack(push,2)
#include <exec/types.h>
#include <exec/nodes.h>
#include <exec/lists.h>
#include <powerpc/powerpc.h>
#pragma pack(pop)

#include "../libfunc.h"
#include "../support.h"
#include "../../src/powerpc.h"
#include "../../src/libstructs.h"

/*
    Deletes every pool of the calling task, as WarpOS does (Dennis' library leaves 
    it empty). That frees all AllocVecPPC memory, which comes from the task's pools
    on tp_TaskPools (allocvecppc.c), and the pools the program created itself with
    CreatePoolPPC as well.
*/
void L_FreeAllMem(struct PrivatePPCBase* PowerPCBase)
{
    DFUNC(kprintf("[PPC] powerpc.library/FreeAllMem()\n"));

    struct poolHeader* currPool = (struct poolHeader*)PowerPCBase->pp_ThisPPCProc->tp_TaskPools.lh_Head;
    struct poolHeader* nextPool;

    while ((nextPool = (struct poolHeader*)currPool->ph_Node.mln_Succ) != NULL)
    {
        L_DeletePoolPPC(PowerPCBase, currPool);
        currPool = nextPool;
    }
}
