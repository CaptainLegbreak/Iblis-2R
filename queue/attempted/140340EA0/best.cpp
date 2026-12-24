// Returns true at once (moving state 0 to 1) when the state is below 4 and the byte at 0x11 is set. Otherwise finds
// the handler whose id matches the one at 0x18 in the owner's handler list and returns what its callback returns,
// or false when there is none. Asserts on a negative id.
#include "D2Assert.h"

struct Handler_140340EA0
{
    int nId;                                    // 0x000
    char unk0x004[0x308 - 0x004];
    bool (*pfnCallback)(Handler_140340EA0* pHandler);   // 0x308
    Handler_140340EA0* pNext;                   // 0x310
};
struct HandlerList_140340EA0
{
    Handler_140340EA0* pFirst;                  // 0x00
};
struct Owner_140340EA0
{
    char unk0x0000[0x21D8];
    HandlerList_140340EA0* pHandlers;           // 0x21D8
};
struct State_140340EA0
{
    char unk0x00[0x08];
    Owner_140340EA0* game;                    // 0x08
    char unk0x10[0x11 - 0x10];
    unsigned char active;                       // 0x11
    char unk0x12[0x14 - 0x12];
    unsigned char nState;                       // 0x14
    char unk0x15[0x18 - 0x15];
    int nTargetQuest;                             // 0x18
};

struct D2QuestDataStrc;
void QUESTS_StateDebug(D2QuestDataStrc* quest, int state);   // 0x000000014031BB80

inline Handler_140340EA0* FindHandler_140340EA0(HandlerList_140340EA0* pList, int nId)
{
    D2_ASSERT(nId >= 0);
    if (pList)
    {
        for (Handler_140340EA0* pHandler = pList->pFirst; pHandler; pHandler = pHandler->pNext)
        {
            if (pHandler->nId == nId)
                return pHandler;
        }
    }
    return nullptr;
}

// 0x0000000140340EA0
bool sub_0000000140340EA0(State_140340EA0* pState)
{
    if (pState->nState < 4 && pState->active)
    {
        if (pState->nState == 0)
            QUESTS_StateDebug(reinterpret_cast<D2QuestDataStrc*>(pState), 1);
        return true;
    }
    Handler_140340EA0* pHandler = FindHandler_140340EA0(pState->game->pHandlers, pState->nTargetQuest);
    if (!pHandler)
        return false;
    bool (*pfnCallback)(Handler_140340EA0*) = pHandler->pfnCallback;
    return pfnCallback(pHandler);
}
