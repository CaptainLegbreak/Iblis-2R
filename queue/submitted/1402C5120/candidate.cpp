#include "D2Assert.h"
#include <atomic>

// Reconstructed game control block: two reserved slots precede destroy/delete.
// Atomic counters retain the observed increment-if-live and acq_rel release behavior.
struct RefCount_140236970
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    std::atomic<long> nUses;                        // 0x08
    std::atomic<long> nWeaks;                       // 0x0C
};

typedef unsigned char uint8_t;

struct Unit;
struct D2GameStrc;

struct Target_140313930
{
    int nId;                                // 0x000
};

struct D2PlayerDataStrc
{
    char unk0x000[0xF0];
    Target_140313930* pClient;              // 0x0F0
};

struct Unit_140236970
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    char unk0x00C[4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x018[0x90 - 0x18];
    void* pDefault;                         // 0x090
    void* pObject;                          // 0x098
    RefCount_140236970* pRep;               // 0x0A0
};

inline bool IncrementIfNonZero_140236970(RefCount_140236970* pRep)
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

inline void Release_140236970(RefCount_140236970* pRep)
{
    if (pRep->nUses-- == 1)
    {
        pRep->Destroy();
        if (pRep->nWeaks-- == 1)
            pRep->DeleteThis();
    }
}

struct Ref_140236970
{
    void* pObject;                              // 0x00
    RefCount_140236970* pRep;                   // 0x08

    ~Ref_140236970()
    {
        if (pRep)
            Release_140236970(pRep);
    }
};

struct D2UnitStrc
{
    char unk0x000[8];
    int dwUnitId;                           // 0x008
    char unk0x00C[0x158 - 0x0C];
    D2UnitStrc* pListNext;                  // 0x158
};

struct StringRange_140313930
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
};

struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313930* pName);
};
extern char g_0000000141915830[];   // 0x0000000141915830

struct HeapAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
void* sub_0000000140236970(Unit* pUnitArg);   // 0x0000000140236970
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0
D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);   // 0x000000014032BC10
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032A3A0

struct Corpse_1402C5120
{
    int nUnitId;                            // 0x00
    char unk0x04[0x10 - 4];
    Corpse_1402C5120* pNext;                // 0x10
};

struct Inventory_1402C5120
{
    char unk0x00[0x68];
    Corpse_1402C5120* pFirstCorpse;         // 0x68
    Corpse_1402C5120* pLastCorpse;          // 0x70
    int nCorpses;                           // 0x78
};

#pragma pack(push, 1)
struct Packet_1402C5120
{
    uint8_t nHeader;                        // 0x00
    uint8_t nUnitType;                      // 0x01
    int nUnitId;                            // 0x02
};
#pragma pack(pop)

inline void LockTo(Unit_140236970* pUnit, Ref_140236970& tRef)
{
    tRef.pObject = nullptr;
    tRef.pRep = pUnit->pRep;
    if (tRef.pRep)
    {
        if (IncrementIfNonZero_140236970(tRef.pRep))
            tRef.pObject = pUnit->pObject;
        else
            tRef.pRep = nullptr;
    }
}

inline Ref_140236970 Lock(Unit_140236970* pUnit)
{
    Ref_140236970 tRef;
    LockTo(pUnit, tRef);
    return tRef;
}

struct RefC : Ref_140236970
{
    RefC() { pObject = nullptr; pRep = nullptr; }
    explicit RefC(Unit_140236970* pUnit)
    {
        pObject = nullptr;
        pRep = nullptr;
        if (pUnit->pRep && IncrementIfNonZero_140236970(pUnit->pRep))
        {
            pObject = pUnit->pObject;
            pRep = pUnit->pRep;
        }
    }
    void* get() const { return pObject; }
};

inline void* Pick(const Ref_140236970& t, void* pDefault)
{
    if (t.pObject)
        return t.pObject;
    return pDefault;
}

inline Inventory_1402C5120* GetInventory(Unit_140236970* pUnit)
{
    Ref_140236970 tRef;
    Ref_140236970* pRef = &tRef;
    LockTo(pUnit, *pRef);
    if (pRef->pObject)
        return static_cast<Inventory_1402C5120*>(pRef->pObject);
    return static_cast<Inventory_1402C5120*>(pUnit->pDefault);
}

inline void SendRemove(Target_140313930* pTarget, int nUnitType, int nUnitId)
{
    Packet_1402C5120 tPacket;
    tPacket.nHeader = 0x0A;
    tPacket.nUnitType = nUnitType;
    tPacket.nUnitId = nUnitId;
    if (!pTarget)
        return;
    sub_00000001403147B0(pTarget);
    StringRange_140313930 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pTarget->nId, &tRange);
}

__forceinline Target_140313930* GetClient(Unit_140236970* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 0)
        return nullptr;
    return pUnit->pPlayerData->pClient;
}

inline D2UnitStrc* FindUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_000000014032BC10(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->dwUnitId == nUnitId)
            return pUnit;
    return nullptr;
}

inline void INVENTORY_FreeCorpse(Inventory_1402C5120* pInventory, int nUnitId)
{
    Corpse_1402C5120* p = pInventory->pFirstCorpse;
    Corpse_1402C5120* pPrevious = p;
    for (; p; p = p->pNext)
    {
        if (p->nUnitId == nUnitId)
        {
            if (p == pInventory->pFirstCorpse)
                pInventory->pFirstCorpse = pInventory->pFirstCorpse->pNext;
            if (p == pInventory->pLastCorpse)
                pInventory->pLastCorpse = pPrevious != p ? pPrevious : nullptr;
            pPrevious->pNext = p->pNext;
            --pInventory->nCorpses;
            sub_000000014075F1C0();
            reinterpret_cast<HeapAllocator*>((char*)&allocator)->Free(p);
            return;
        }
        pPrevious = p;
    }
}

// Takes every corpse of a player out of the game: tells the player's client, removes the unit and drops the entry.
// 0x00000001402C5120
void sub_00000001402C5120(D2GameStrc* pGame, Unit* pUnitArg)
{
    Unit_140236970* pUnit = reinterpret_cast<Unit_140236970*>(pUnitArg);
    Corpse_1402C5120* pNext;
    for (Corpse_1402C5120* pCorpse = static_cast<Inventory_1402C5120*>(sub_0000000140236970(pUnitArg))->pFirstCorpse; pCorpse; pCorpse = pNext)
    {
        const int nUnitId = pCorpse->nUnitId;
        SendRemove(GetClient(pUnit), 0, nUnitId);
        Remove(pGame, FindUnit(pGame, 0, nUnitId));
        pNext = pCorpse->pNext;
        INVENTORY_FreeCorpse(GetInventory(pUnit), nUnitId);
    }
}
