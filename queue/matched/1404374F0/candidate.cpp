#include "D2Assert.h"
#include <atomic>

struct Unit;
struct Game
{
    unsigned char reserved[260];
    unsigned char difficulty;               // 0x104
};
struct Quest_1404374F0
{
    void* callbacks;                        // 0x00
    Game* game;                             // 0x08
    unsigned char reserved[4];              // 0x10
    unsigned char bActive;                  // 0x14
};
struct QuestFlags_1404374F0
{
    unsigned char aData[0x60];              // 0x00
};

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

// Reconstructed game control block: two reserved slots precede destroy/delete.
// Atomic counters retain the observed increment-if-live and acq_rel release behavior.
struct RefCount_14027D6D0
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    std::atomic<long> nUses;                        // 0x08
    std::atomic<long> nWeaks;                       // 0x0C
};

struct Unit_14027D6D0
{
    char pad00[0x90];
    void* pDefault;                             // 0x90
    void* pObject;                              // 0x98
    RefCount_14027D6D0* pRep;                   // 0xA0
};

inline bool IncrementIfNonZero_14027D6D0(RefCount_14027D6D0* pRep)
{
    long nCount;
    do
    {
        nCount = pRep->nUses.load(std::memory_order_relaxed);
        if (nCount == 0)
            return false;
    } while (_InterlockedCompareExchange(reinterpret_cast<volatile long*>(&pRep->nUses), nCount + 1, nCount) != nCount);
    return true;
}

inline void Release_14027D6D0(RefCount_14027D6D0* pRep)
{
    if (pRep->nUses.fetch_sub(1, std::memory_order_acq_rel) == 1)
    {
        pRep->Destroy();
        long nWeaks = pRep->nWeaks.fetch_sub(1, std::memory_order_acq_rel);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
}

struct Ref_14027D6D0
{
    void* pObject;                              // 0x00
    RefCount_14027D6D0* pRep;                   // 0x08

    ~Ref_14027D6D0()
    {
        if (pRep)
            Release_14027D6D0(pRep);
    }
};

// 0x000000014027D6D0
static __declspec(noinline) void* sub_000000014027D6D0(Unit_14027D6D0* pUnit)
{
    Ref_14027D6D0 tRef;
    tRef.pObject = nullptr;
    tRef.pRep = pUnit->pRep;
    if (tRef.pRep)
    {
        if (IncrementIfNonZero_14027D6D0(tRef.pRep))
            tRef.pObject = pUnit->pObject;
        else
            tRef.pRep = nullptr;
    }
    if (tRef.pObject)
        return tRef.pObject;
    return pUnit->pDefault;
}

struct Inventory;
Unit*ITEMS_FindQuestItemInInventory(Inventory*pInventory,unsigned code,unsigned char diff);   // 0x000000014032D450

const unsigned int g_dwBitMasks[32] = { 0x1u, 0x2u, 0x4u, 0x8u, 0x10u, 0x20u, 0x40u, 0x80u, 0x100u, 0x200u, 0x400u, 0x800u, 0x1000u, 0x2000u, 0x4000u, 0x8000u, 0x10000u, 0x20000u, 0x40000u, 0x80000u, 0x100000u, 0x200000u, 0x400000u, 0x800000u, 0x1000000u, 0x2000000u, 0x4000000u, 0x8000000u, 0x10000000u, 0x20000000u, 0x40000000u, 0x80000000u };   // 0x000000014165ABB0
inline int GetFlag(QuestFlags_1404374F0* pFlags, int nQuest, int nState)
{
    long long nIndex = (long long)(nQuest * 16) + nState;
    return (pFlags->aData[nIndex >> 3] & g_dwBitMasks[nIndex & 7]) != 0;
}
inline void* FindQuestItem(void* p, unsigned int nCode, unsigned char n) { return ((void*)ITEMS_FindQuestItemInInventory((Inventory*)p, nCode, n)); }

// Quest status check for event 254: true unless the player has no matching entry for the game's difficulty
// (skipped when the quest is active and neither flag is set).
// 0x00000001404374F0
bool sub_00000001404374F0(Quest_1404374F0* pQuest, unsigned short nEvent, Unit* pPlayer, QuestFlags_1404374F0** ppFlags)
{
    if (nEvent == 254)
    {
        if (pQuest->bActive == 1)
        {
            D2_ASSERT(ppFlags);
            QuestFlags_1404374F0* pFlags = *ppFlags;
            if (!GetFlag(pFlags, 17, 0) && !GetFlag(pFlags, 17, 15))
                return true;
        }
        unsigned char nDifficulty = pQuest->game->difficulty;
        if (FindQuestItem(sub_000000014027D6D0((Unit_14027D6D0*)pPlayer), 0x20626262, nDifficulty))
            return true;
    }
    return false;
}
