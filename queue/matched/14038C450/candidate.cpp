// Returns true at once (moving state 0 to 1) when the state is below 4 and the byte at 0x11 is set. Otherwise finds
// the handler whose id matches the one at 0x18 in the owner's handler list and returns what its callback returns,
// or false when there is none. Asserts on a negative id.
#include "D2Assert.h"

struct Handler_14038C450
{
    int nId;                                    // 0x000
    char unk0x004[0x308 - 0x004];
    bool (*pfnCallback)(Handler_14038C450* pHandler);   // 0x308
    Handler_14038C450* pNext;                   // 0x310
};
struct HandlerList_14038C450
{
    Handler_14038C450* pFirst;                  // 0x00
};
struct Owner_14038C450
{
    char unk0x0000[0x21D8];
    HandlerList_14038C450* pHandlers;           // 0x21D8
};
struct State_14038C450
{
    char unk0x00[0x08];
    Owner_14038C450* game;                    // 0x08
    char unk0x10[0x11 - 0x10];
    unsigned char active;                       // 0x11
    char unk0x12[0x14 - 0x12];
    unsigned char nState;                       // 0x14
    char unk0x15[0x18 - 0x15];
    int nTargetQuest;                             // 0x18
};

struct D2QuestDataStrc;
void QUESTS_StateDebug(D2QuestDataStrc* quest, int state);   // 0x0000000140367AF0

inline Handler_14038C450* FindHandler_14038C450(HandlerList_14038C450* pList, int nId)
{
    D2_ASSERT(nId >= 0);
    if (pList)
    {
        for (Handler_14038C450* pHandler = pList->pFirst; pHandler; pHandler = pHandler->pNext)
        {
            if (pHandler->nId == nId)
                return pHandler;
        }
    }
    return nullptr;
}

// 0x000000014038C450
bool sub_000000014038C450(State_14038C450* pState)
{
    if (pState->nState < 4 && pState->active)
    {
        if (pState->nState == 0)
            QUESTS_StateDebug(reinterpret_cast<D2QuestDataStrc*>(pState), 1);
        return true;
    }
    Handler_14038C450* pHandler = FindHandler_14038C450(pState->game->pHandlers, pState->nTargetQuest);
    if (!pHandler)
        return false;
    bool (*pfnCallback)(Handler_14038C450*) = pHandler->pfnCallback;
    return pfnCallback(pHandler);
}
