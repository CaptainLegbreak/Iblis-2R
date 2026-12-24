// Returns true at once when the state is not 7 and the byte at 0x11 is set. Otherwise finds
// the handler whose id matches the one at 0x18 in the owner's handler list and returns what its callback returns,
// or false when there is none. Asserts on a negative id.
#include "D2Assert.h"

struct Handler_1403F29D0
{
    int nId;                                    // 0x000
    char unk0x004[0x308 - 0x004];
    bool (*pfnCallback)(Handler_1403F29D0* pHandler);   // 0x308
    Handler_1403F29D0* pNext;                   // 0x310
};
struct HandlerList_1403F29D0
{
    Handler_1403F29D0* pFirst;                  // 0x00
};
struct Owner_1403F29D0
{
    char unk0x0000[0x21D8];
    HandlerList_1403F29D0* pHandlers;           // 0x21D8
};
struct State_1403F29D0
{
    char unk0x00[0x08];
    Owner_1403F29D0* pOwner;                    // 0x08
    char unk0x10[0x11 - 0x10];
    unsigned char bReady;                       // 0x11
    char unk0x12[0x14 - 0x12];
    unsigned char nState;                       // 0x14
    char unk0x15[0x18 - 0x15];
    int nHandlerId;                             // 0x18
};

inline Handler_1403F29D0* FindHandler_1403F29D0(HandlerList_1403F29D0* pList, int nId)
{
    D2_ASSERT(nId >= 0);
    if (pList)
    {
        for (Handler_1403F29D0* pHandler = pList->pFirst; pHandler; pHandler = pHandler->pNext)
        {
            if (pHandler->nId == nId)
                return pHandler;
        }
    }
    return nullptr;
}

// 0x00000001403F29D0
bool sub_00000001403F29D0(State_1403F29D0* pState)
{
    if (pState->nState != 7 && pState->bReady)
        return true;
    Handler_1403F29D0* pHandler = FindHandler_1403F29D0(pState->pOwner->pHandlers, pState->nHandlerId);
    if (!pHandler)
        return false;
    bool (*pfnCallback)(Handler_1403F29D0*) = pHandler->pfnCallback;
    return pfnCallback(pHandler);
}
