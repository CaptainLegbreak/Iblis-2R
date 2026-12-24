#include "D2Assert.h"

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct Allocator_14023A860
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141C1BEE0[];   // 0x0000000141C1BEE0

inline Allocator_14023A860* GetAllocator()
{
    sub_000000014075F1C0();
    return reinterpret_cast<Allocator_14023A860*>(g_0000000141C1BEE0);
}

struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D25E60;   // 0x0000000141D25E60
extern _RTL_SRWLOCK g_0000000141D25EF8;   // 0x0000000141D25EF8
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0

struct Inventory;
void sub_000000014023DFE0(Inventory* self);   // 0x000000014023DFE0
struct Table_14023A860
{
    char unk0x00[0x20];
    void Clear();   // 0x0000000140077120
    ~Table_14023A860() { Clear(); }
};
struct Waypoints_14023A860 { unsigned short wSignature; };
struct Quests_14023A860 { void* pBuffer; };

struct PlayerData_14023A860
{
    char unk0x00[0x40];
    Quests_14023A860* apQuests[3];          // 0x40
    Waypoints_14023A860* apWaypoints[3];    // 0x58
    char unk0x70[0x108 - 0x70];
    Inventory* pTrade;                      // 0x108
    char unk0x110[0x218 - 0x110];
    char* pNode;                            // 0x218
    Table_14023A860 t220;                   // 0x220
    Table_14023A860 t240;                   // 0x240
    Table_14023A860 t260;                   // 0x260

    void Destroy() { t260.Clear(); t240.Clear(); t220.Clear(); if (pTrade) sub_000000014023DFE0(pTrade); }
};
struct Unit_14023A860
{
    char unk0x00[0x10];
    PlayerData_14023A860* pPlayerData;      // 0x10
};

inline void FreeNode(char* pNode)
{
    if (pNode)
    {
        struct G_ { decltype(&g_0000000141D25EF8) p; G_(decltype(&g_0000000141D25EF8) q) : p(q) { AcquireSRWLockExclusive(p); } ~G_() { ReleaseSRWLockExclusive(p); } } g_(&g_0000000141D25EF8);
        sub_0000000140B4DDE0(&g_0000000141D25E60, pNode);
    }
}
inline void FreeQuests(Quests_14023A860* pQuests)
{
    if (pQuests)
    {
        Allocator_14023A860* pAllocator = GetAllocator();
        void* pBuffer = pQuests->pBuffer;
        if (pBuffer)
            pAllocator->Free(pBuffer);
        GetAllocator()->Free(pQuests);
    }
}
inline void FreeWaypoints(Waypoints_14023A860* pWaypoints)
{
    if (pWaypoints->wSignature != 0x102)
    {
        D2_ASSERT(pWaypoints->wSignature == 0 || pWaypoints->wSignature == 0x101);
        pWaypoints->wSignature = 0x102;
    }
    GetAllocator()->Free(pWaypoints);
}

template <class T> inline void Delete(Allocator_14023A860* pAllocator, T* pData)
{
    if (pData)
    {
        pData->Destroy();
        pAllocator->Free(pData);
    }
}

// Frees the unit's player data: the node, three quest records, three waypoint records, the trade inventory and the data itself.
// 0x000000014023A860
void sub_000000014023A860(Unit_14023A860* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->pPlayerData);
    FreeNode(pUnit->pPlayerData->pNode);
    for (long long i = 0; i < 3; ++i)
    {
        FreeQuests(pUnit->pPlayerData->apQuests[i]);
        FreeWaypoints(pUnit->pPlayerData->apWaypoints[i]);
    }
    Delete(GetAllocator(), pUnit->pPlayerData);
    pUnit->pPlayerData = nullptr;
}
