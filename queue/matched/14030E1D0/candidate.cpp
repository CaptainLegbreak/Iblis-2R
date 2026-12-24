#include "D2Assert.h"
#include <atomic>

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

typedef unsigned char uint8_t;

struct Unit;
struct D2GameStrc;

struct Target_14035EB80
{
    int nId;                                // 0x000
};

struct D2PlayerDataStrc
{
    char unk0x000[0xF0];
    Target_14035EB80* pClient;              // 0x0F0
};

struct Unit_14027D6D0
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    char unk0x00C[4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x018[0x90 - 0x18];
    void* pDefault;                         // 0x090
    void* pObject;                          // 0x098
    RefCount_14027D6D0* pRep;               // 0x0A0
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
    if (pRep->nUses-- == 1)
    {
        pRep->Destroy();
        if (pRep->nWeaks-- == 1)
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

struct D2UnitStrc
{
    char unk0x000[8];
    int dwUnitId;                           // 0x008
    char unk0x00C[0x158 - 0x0C];
    D2UnitStrc* pListNext;                  // 0x158
};

struct StringRange_14035EB80
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
};

struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

struct HeapAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
void* sub_000000014027D6D0(Unit* pUnitArg);   // 0x000000014027D6D0
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10
D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);   // 0x0000000140377260
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403757F0

struct Corpse_14030E1D0
{
    int nUnitId;                            // 0x00
    char unk0x04[0x10 - 4];
    Corpse_14030E1D0* pNext;                // 0x10
};

struct Inventory_14030E1D0
{
    char unk0x00[0x68];
    Corpse_14030E1D0* pFirstCorpse;         // 0x68
    Corpse_14030E1D0* pLastCorpse;          // 0x70
    int nCorpses;                           // 0x78
};

#pragma pack(push, 1)
struct Packet_14030E1D0
{
    uint8_t nHeader;                        // 0x00
    uint8_t nUnitType;                      // 0x01
    int nUnitId;                            // 0x02
};
#pragma pack(pop)

inline void LockTo(Unit_14027D6D0* pUnit, Ref_14027D6D0& tRef)
{
    tRef.pObject = nullptr;
    tRef.pRep = pUnit->pRep;
    if (tRef.pRep)
    {
        if (IncrementIfNonZero_14027D6D0(tRef.pRep))
            tRef.pObject = pUnit->pObject;
        else
            tRef.pRep = nullptr;
    }
}

inline Ref_14027D6D0 Lock(Unit_14027D6D0* pUnit)
{
    Ref_14027D6D0 tRef;
    LockTo(pUnit, tRef);
    return tRef;
}

struct RefC : Ref_14027D6D0
{
    RefC() { pObject = nullptr; pRep = nullptr; }
    explicit RefC(Unit_14027D6D0* pUnit)
    {
        pObject = nullptr;
        pRep = nullptr;
        if (pUnit->pRep && IncrementIfNonZero_14027D6D0(pUnit->pRep))
        {
            pObject = pUnit->pObject;
            pRep = pUnit->pRep;
        }
    }
    void* get() const { return pObject; }
};

inline void* Pick(const Ref_14027D6D0& t, void* pDefault)
{
    if (t.pObject)
        return t.pObject;
    return pDefault;
}

inline Inventory_14030E1D0* GetInventory(Unit_14027D6D0* pUnit)
{
    Ref_14027D6D0 tRef;
    Ref_14027D6D0* pRef = &tRef;
    LockTo(pUnit, *pRef);
    if (pRef->pObject)
        return static_cast<Inventory_14030E1D0*>(pRef->pObject);
    return static_cast<Inventory_14030E1D0*>(pUnit->pDefault);
}

inline void SendRemove(Target_14035EB80* pTarget, int nUnitType, int nUnitId)
{
    Packet_14030E1D0 tPacket;
    tPacket.nHeader = 0x0A;
    tPacket.nUnitType = nUnitType;
    tPacket.nUnitId = nUnitId;
    if (!pTarget)
        return;
    sub_000000014035FA10(pTarget);
    StringRange_14035EB80 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
    reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pTarget->nId, &tRange);
}

__forceinline Target_14035EB80* GetClient(Unit_14027D6D0* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 0)
        return nullptr;
    return pUnit->pPlayerData->pClient;
}

inline D2UnitStrc* FindUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->dwUnitId == nUnitId)
            return pUnit;
    return nullptr;
}

inline void INVENTORY_FreeCorpse(Inventory_14030E1D0* pInventory, int nUnitId)
{
    Corpse_14030E1D0* p = pInventory->pFirstCorpse;
    Corpse_14030E1D0* pPrevious = p;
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
            sub_00000001407D0100();
            reinterpret_cast<HeapAllocator*>((char*)&allocator)->Free(p);
            return;
        }
        pPrevious = p;
    }
}

// Takes every corpse of a player out of the game: tells the player's client, removes the unit and drops the entry.
// 0x000000014030E1D0
void sub_000000014030E1D0(D2GameStrc* pGame, Unit* pUnitArg)
{
    Unit_14027D6D0* pUnit = reinterpret_cast<Unit_14027D6D0*>(pUnitArg);
    Corpse_14030E1D0* pNext;
    for (Corpse_14030E1D0* pCorpse = static_cast<Inventory_14030E1D0*>(sub_000000014027D6D0(pUnitArg))->pFirstCorpse; pCorpse; pCorpse = pNext)
    {
        const int nUnitId = pCorpse->nUnitId;
        SendRemove(GetClient(pUnit), 0, nUnitId);
        Remove(pGame, FindUnit(pGame, 0, nUnitId));
        pNext = pCorpse->pNext;
        INVENTORY_FreeCorpse(GetInventory(pUnit), nUnitId);
    }
}
