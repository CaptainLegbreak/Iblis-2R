// Returns true at once (moving state 0 to 1) when the state is below 5 and the byte at 0x11 is set. Otherwise finds
// the handler whose id matches the one at 0x18 in the owner's handler list and returns what its callback returns,
// or false when there is none. Asserts on a negative id.
#include "D2Assert.h"

struct Handler_1403893F0
{
    int nId;                                    // 0x000
    char unk0x004[0x308 - 0x004];
    bool (*pfnCallback)(Handler_1403893F0* pHandler);   // 0x308
    Handler_1403893F0* pNext;                   // 0x310
};
struct HandlerList_1403893F0
{
    Handler_1403893F0* pFirst;                  // 0x00
};
struct Owner_1403893F0
{
    char unk0x0000[0x21D8];
    HandlerList_1403893F0* pHandlers;           // 0x21D8
};
struct State_1403893F0
{
    char unk0x00[0x08];
    Owner_1403893F0* pOwner;                    // 0x08
    char unk0x10[0x11 - 0x10];
    unsigned char bReady;                       // 0x11
    char unk0x12[0x14 - 0x12];
    unsigned char nState;                       // 0x14
    char unk0x15[0x18 - 0x15];
    int nHandlerId;                             // 0x18
};

inline Handler_1403893F0* FindHandler_1403893F0(HandlerList_1403893F0* pList, int nId)
{
    D2_ASSERT(nId >= 0);
    if (pList)
    {
        for (Handler_1403893F0* pHandler = pList->pFirst; pHandler; pHandler = pHandler->pNext)
        {
            if (pHandler->nId == nId)
                return pHandler;
        }
    }
    return nullptr;
}

// 0x00000001403893F0
bool sub_00000001403893F0(State_1403893F0* pState)
{
    if (pState->nState < 5 && pState->bReady)
    {
        if (pState->nState == 0)
            pState->nState = 1;
        return true;
    }
    Handler_1403893F0* pHandler = FindHandler_1403893F0(pState->pOwner->pHandlers, pState->nHandlerId);
    if (!pHandler)
        return false;
    bool (*pfnCallback)(Handler_1403893F0*) = pHandler->pfnCallback;
    return pfnCallback(pHandler);
}
