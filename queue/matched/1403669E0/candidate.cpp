// Iblis-Codex's QUESTS_CreateTimer (1.14d 0x00543F10, Source/D2Game/Quests/QUESTS.CPP). D2R allocates the timer
// through a global allocator object (virtual Alloc(size, alignment)) instead of FOG_AllocPool.
#include "D2Assert.h"


struct D2GameStrc;
struct D2QuestDataStrc;
struct D2QuestTimerStrc;

typedef bool (*QUESTUPDATE)(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);

struct D2QuestTimerStrc
{
    QUESTUPDATE pfUpdate;               // 0x00
    D2QuestDataStrc* pQuest;            // 0x08
    union
    {
        struct
        {
            unsigned int dwTicks;       // 0x10
            unsigned int dwTimeout;     // 0x14
        };
        unsigned long long qwTicks;     // 0x10
    };
    D2QuestTimerStrc* pNext;            // 0x18
};

struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;        // 0x00
    int bExecuting;                     // 0x08
    int bPickedSet;                     // 0x0C
    void* pQuestFlags;                  // 0x10
    D2QuestTimerStrc* pTimer;           // 0x18
    unsigned int dwTick;                // 0x20
};

struct D2GameStrc
{
    char pad0x00[0x21D8];
    D2QuestInfoStrc* pQuestControl;     // 0x21D8
};

struct D2QuestDataStrc
{
    int nQuestNo;                       // 0x00
    D2GameStrc* pGame;                  // 0x08
};

struct D2AllocatorStrc
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
};

struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

// 0x00000001403669E0
void QUESTS_CreateTimer(D2QuestDataStrc* pQuest, QUESTUPDATE pfnCallback, int nTicks)
{
    D2QuestInfoStrc* pQuestControl = pQuest->pGame->pQuestControl;
    if (!pQuestControl)
    {
        return;
    }

    D2_ASSERT(!pQuestControl->bExecuting);

    D2QuestTimerStrc* pPrevious = pQuestControl->pTimer;
    sub_00000001407D0100();
    D2QuestTimerStrc* pQuestTimer = (D2QuestTimerStrc*)((D2AllocatorStrc*)((char*)&allocator))->Alloc(sizeof(D2QuestTimerStrc), 16);
    pQuestTimer->qwTicks = 0;
    pQuestTimer->pNext = pPrevious;
    pQuestTimer->pQuest = pQuest;
    pQuestTimer->pfUpdate = pfnCallback;
    pQuestTimer->dwTicks = nTicks + pQuestControl->dwTick;
    pQuestTimer->dwTimeout = nTicks;
    pQuestControl->pTimer = pQuestTimer;
}
