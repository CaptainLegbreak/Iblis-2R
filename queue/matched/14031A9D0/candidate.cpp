#include "D2Assert.h"
#include <new>

struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char p004[0x44];
    unsigned int dwObjectGUID;              // 0x048
    char p04C[0x1D];
    bool bObjectInitialized;                // 0x069
    char p06A[0x2A6];
    D2QuestDataStrc* next;                  // 0x310
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
};
struct D2GameStrc
{
    char p0000[0x21D8];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2QuestChainStrc
{
    D2QuestDataStrc* pQuest = nullptr;      // 0x00
    D2QuestChainStrc* pNext = nullptr;      // 0x08
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int id;                        // 0x08
    char p00C[0xB4];
    D2QuestChainStrc* pQuestEvents;          // 0xC0
};

struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern IAllocator_415AEB00 allocator; // 0x0000000141C1BEE0

inline IAllocator_415AEB00* GetDefaultAllocator()
{
    sub_000000014075F1C0();
    return &allocator;
}

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuest)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuest = pGame->pQuestControl->pLastQuest; pQuest; pQuest = pQuest->next)
    {
        if (pQuest->id == nQuest)
            return pQuest;
    }
    return nullptr;
}

inline int UNITS_GetUnitType(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline int UNITS_GetClassId(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline unsigned int UNITS_GetUnitId(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

inline D2QuestChainStrc* UNITS_GetQuestChain(const D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pQuestEvents;
}

inline void UNITS_SetQuestChain(D2UnitStrc* pUnit, D2QuestChainStrc* pChain)
{
    D2_ASSERT(pUnit);
    pUnit->pQuestEvents = pChain;
}

inline int QUESTS_AddToChain(D2UnitStrc* pUnit, D2QuestDataStrc* pQuest)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pQuest);
    for (D2QuestChainStrc* pChain = UNITS_GetQuestChain(pUnit); pChain && pChain->pQuest; pChain = pChain->pNext)
    {
        if (pChain->pQuest == pQuest)
            return 0;
    }
    D2QuestChainStrc* pNew = new (GetDefaultAllocator()->Alloc(sizeof(D2QuestChainStrc), alignof(D2QuestChainStrc) * 2)) D2QuestChainStrc;
    pNew->pQuest = pQuest;
    pNew->pNext = UNITS_GetQuestChain(pUnit);
    UNITS_SetQuestChain(pUnit, pNew);
    return 1;
}

// Ties a unit to a quest; an object that Cain's quest waits for is noted in the quest as well.
// 0x000000014031A9D0
int QUESTS_CreateChainRecord(D2GameStrc* pGame, D2UnitStrc* pUnit, int nQuest)
{
    D2_ASSERT(nQuest >= 0);
    D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pGame, nQuest);
    if (!pQuest)
        return 0;
    const int nUnitType = UNITS_GetUnitType(pUnit);
    if (nQuest == 4 && nUnitType == 2 && UNITS_GetClassId(pUnit) == 61)
    {
        pQuest->bObjectInitialized = true;
        pQuest->dwObjectGUID = UNITS_GetUnitId(pUnit);
    }
    return QUESTS_AddToChain(pUnit, pQuest);
}
