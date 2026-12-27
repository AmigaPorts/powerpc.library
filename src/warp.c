/*
    Copyright © 2026 Michal Schulz <michal.schulz@gmx.de>
    https://github.com/michalsc

    This Source Code Form is subject to the terms of the
    Mozilla Public License, v. 2.0. If a copy of the MPL was not distributed
    with this file, You can obtain one at http://mozilla.org/MPL/2.0/.
*/

#include <exec/types.h>
#include <exec/libraries.h>
#include <exec/execbase.h>
#include <common/compiler.h>
#include <proto/exec.h>

#include "powerpc.h"
#include "powerpc_private.h"

/*
    Dummy warp.library. WarpOS 5 software (WarpDT, the warp datatypes) opens
    warp.library to find out that WarpOS is there, and gives up without it. On
    Sonnet cards Dennis van der Boon's library builds the same dummy; nothing here
    needs the PPC: the library only has to exist, open and close.

    Version 5.1: Dennis' dummy reports 5.2 since it carries the address-space
    functions iFUSION calls (CalcTableSize, AddAddrSpace, RemoveAddrSpace, ReadRC);
    5.1 says they are not there. The jump table still reaches as far as WarpOS's
    (LVO -414), every unused vector returning 0, so a call to one of them comes
    back instead of jumping in front of the table.
*/

#define WARP_VERSION    5
#define WARP_REVISION   1
#define WARP_VECTORS    69      /* LVO -6 .. -414 */

struct WarpBase {
    struct Library  wb_Lib;
    APTR            wb_PowerPCBase;
};

static const char warpName[] = "warp.library";
static const char warpIdString[] = "warp.library 5.1 (27.12.2026) Emu68 dummy\r\n";

static struct Library * W_Open(REGARG(struct Library *WarpBase, "a6"))
{
    WarpBase->lib_OpenCnt++;
    WarpBase->lib_Flags &= ~LIBF_DELEXP;

    return WarpBase;
}

static BPTR W_Close(REGARG(struct Library *WarpBase, "a6"))
{
    WarpBase->lib_OpenCnt--;

    return 0;       /* never expunged */
}

static BPTR W_Expunge(REGARG(struct Library *WarpBase, "a6"))
{
    WarpBase->lib_Flags |= LIBF_DELEXP;

    return 0;
}

static ULONG W_Reserved(void)
{
    return 0;
}

void InitWarpLibrary(struct PrivatePPCBase *PowerPCBase)
{
    struct ExecBase *SysBase = PowerPCBase->pp_Public.PPC_SysLib;
    APTR vectors[WARP_VECTORS + 1];
    struct WarpBase *WarpBase;
    int i;

    /* A warp.library someone installed already stays */
    Forbid();
    struct Node *existing = FindName(&SysBase->LibList, (CONST_STRPTR)warpName);
    Permit();

    if (existing)
    {
        bug("[PPC.m68k] warp.library already present, dummy not installed\n");
        return;
    }

    vectors[0] = (APTR)W_Open;
    vectors[1] = (APTR)W_Close;
    vectors[2] = (APTR)W_Expunge;
    for (i = 3; i < WARP_VECTORS; i++)
        vectors[i] = (APTR)W_Reserved;
    vectors[WARP_VECTORS] = (APTR)-1;

    WarpBase = (struct WarpBase *)MakeLibrary(vectors, NULL, NULL, sizeof(struct WarpBase), 0);

    if (WarpBase)
    {
        WarpBase->wb_Lib.lib_Node.ln_Type = NT_LIBRARY;
        WarpBase->wb_Lib.lib_Node.ln_Name = (char *)warpName;
        WarpBase->wb_Lib.lib_Flags        = LIBF_SUMUSED | LIBF_CHANGED;
        WarpBase->wb_Lib.lib_Version      = WARP_VERSION;
        WarpBase->wb_Lib.lib_Revision     = WARP_REVISION;
        WarpBase->wb_Lib.lib_IdString     = (APTR)warpIdString;
        WarpBase->wb_PowerPCBase          = PowerPCBase;

        AddLibrary(&WarpBase->wb_Lib);

        bug("[PPC.m68k] Dummy warp.library %ld.%ld installed at %08lx\n",
            (ULONG)WARP_VERSION, (ULONG)WARP_REVISION, (ULONG)WarpBase);
    }
}
